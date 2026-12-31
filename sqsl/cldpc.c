/*
	CLDPC.c  -  SQSL stream input functions, pattern

	The 4glWorks application framework
	The Structured Query Scripting Language
	Copyright (C) 1992-2026 Marco Greco (marcogrecopriolo@gmail.com)

	Initial release: Jan 13
	Current release: Dec 26

	This library is free software; you can redistribute it and/or
	modify it under the terms of the GNU Lesser General Public
	License as published by the Free Software Foundation; either
	version 2.1 of the License, or (at your option) any later version.

	This library is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
	Lesser General Public License for more details.

	You should have received a copy of the GNU Lesser General Public
	License along with this library; if not, write to the Free Software
	Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307 USA
*/

#include <ctype.h>
#include <errno.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef HAVE_REGEX
#include <regex.h>
#endif
#include "ccmnc.h"
#include "cfioc.h"
#include "cldpc.h"
#include "csqrc.h"
#include "crqxp.h"

/*
** compiled pattern opcodes
*/
#define LDP_END		0
#define LDP_LITERAL	1
#define LDP_INT		2
#define LDP_FLOAT	3
#define LDP_STRING	4
#define LDP_NUMPICT	5
#define LDP_DATEPICT	6
#define LDP_DTIMEPICT	7

#define LDP_ALIGN(n)		(((n)+7) & ~7)
#define LDP_STEP_DATA(s)	((char *) ((s)+1))
#define LDP_STEP_NEXT(s)	((ldp_step_t *) (LDP_STEP_DATA(s)+LDP_ALIGN((s)->litlen)))

typedef struct ldp_step
{
    int op;		/* LDP_* */
    int width;		/* fixed width (0 = unspecified) */
    int base;		/* numeric base for LDP_INT */
    int litlen;		/* byte length of inline literal or picture */
} ldp_step_t;

typedef struct ldp_buf
{
    char *data;
    size_t len;
    size_t cap;
} ldp_buf_t;

static void ldp_setconnection(char *host, char *name, ca_t *ca, char *private_area);
static void ldp_freestatement(fgw_stmttype *st, int clean);
static void ldp_prepare(fgw_stmttype *st, char *query);
static void ldp_nextrow(fgw_stmttype *st);
static exprstack_t *ldp_nexttoken(int field, fgw_stmttype *st_p);
static int ldp_counttokens(fgw_stmttype *st_p);

typedef struct fgw_stream
{
    exprstack_t *exprlist;	/* stack containing one row of data */
    fgw_tsstype *valhead;	/* per-row decoded value storage */
    int fields, max;
    int eof;
    int scanstart;
    char *pattern;
} fgw_streamtype;

/*
** this source doesn't go in the source list, can't be used directly,
** so NULLs are OK in most places
*/
static fgw_sourcetype ldpsrc = {
    { NULL },			/* some c don't like empty initializer
				   lists */
    { NULL },
    SO_SRCFLG,
    NULL,
    { 0 },			/* ditto */
    NULL,			/* there's only the default connection */
    NULL,			/* just to fool the dynamic loader code.... */
    NULL,
    ldp_setconnection,		/* this just to be on the safe side */
    NULL,
    NULL,
    ldp_freestatement,
    NULL,
    NULL,
    ldp_prepare,
    NULL,
    NULL,
    NULL,
    ldp_nextrow,
    ldp_nexttoken,
    ldp_counttokens,
    NULL,
    NULL
};

static int ldp_buf_grow(ldp_buf_t *b, size_t extra)
{
    size_t need=b->len+extra;
    size_t ncap;
    char *p;

    if (need<=b->cap)
	return 0;
    ncap=b->cap? b->cap*2: 256;
    while (ncap<need)
	ncap*=2;
    if (!(p=(char *) realloc(b->data, ncap)))
	return -1;
    b->data=p;
    b->cap=ncap;
    return 0;
}

static int ldp_buf_append(ldp_buf_t *b, const void *src, size_t n)
{
    if (ldp_buf_grow(b, n))
	return -1;
    if (n)
	memcpy(b->data+b->len, src, n);
    b->len+=n;
    return 0;
}

static int ldp_emit_step(ldp_buf_t *b, int op, int width, int base,
			 const char *data, int litlen)
{
    ldp_step_t st;
    size_t padded=LDP_ALIGN(litlen);
    char zpad[8];

    memset(&st, 0, sizeof(st));
    st.op=op;
    st.width=width;
    st.base=base;
    st.litlen=litlen;
    if (ldp_buf_append(b, &st, sizeof(st)))
	return -1;
    if (litlen>0 && ldp_buf_append(b, data, (size_t) litlen))
	return -1;
    if (padded>(size_t) litlen)
    {
	memset(zpad, 0, sizeof(zpad));
	if (ldp_buf_append(b, zpad, padded-(size_t) litlen))
	    return -1;
    }
    return 0;
}

static int ldp_is_date_token(const char *p, size_t len)
{
    static const char *const toks[] = {
	"yyyy", "ddd", "mmm", "dd", "mm", "yy", "ww", NULL
    };
    size_t i;
    int t;

    for (i=0; i<len; i++)
	for (t=0; toks[t]; t++)
	{
	    size_t tl=strlen(toks[t]);

	    if (i+tl<=len && !strncmp(p+i, toks[t], tl))
		return 1;
	}
    return 0;
}

static int ldp_classify_pict(const char *p, size_t len)
{
    if (memchr(p, '%', len))
	return LDP_DTIMEPICT;
    if (ldp_is_date_token(p, len))
	return LDP_DATEPICT;
    return LDP_NUMPICT;
}

#ifdef USE_INFORMIX
/*
** pre-11.70 Informix dttofmtasc()/dtcvfmtasc() implicitly include a '.'
** before %F, whereas Informix 11.70+ and the PostgreSQL shim do not.
*/
static int ldp_frac_has_dot(void)
{
    static int cached=-1;

    if (cached<0)
    {
	fgw_dtime_t dt;
	exprstack_t in, e;
	char buf[32];
	int n=0;

	memset(&dt, 0, sizeof(dt));
	memset(&in, 0, sizeof(in));
	memset(&e, 0, sizeof(e));
	memset(buf, 0, sizeof(buf));
	in.type=CSTRINGTYPE;
	in.val.string="2024-03-15 10:20:30.123";
	e.type=CDTIMETYPE;
	e.val.datetime=rxu_todtime(&in, &dt, TU_DTENCODE(TU_YEAR, TU_F3), &n);
	cached=(!n &&
		rxu_topictstring(&e, buf, sizeof(buf),
				 "%Y-%m-%d %H:%M:%S%F3", CDTIMETYPE, 0) &&
		strchr(buf, '.')!=NULL);
    }
    return cached;
}
#else
#define ldp_frac_has_dot() 0
#endif

static int ldp_dtime_width(const char *pict, size_t len)
{
    size_t i;
    int w=0;

    for (i=0; i<len; i++)
    {
	if (pict[i]=='%' && i+1<len)
	{
	    i++;
	    switch (pict[i])
	    {
	      case 'Y': w+=4; break;
	      case 'b': w+=3; break;
	      case 'B': return 0;	/* variable width */
	      case 'y':
	      case 'm':
	      case 'd':
	      case 'H':
	      case 'I':
	      case 'M':
	      case 'S':
	      case 'p': w+=2; break;
	      case 'F':
		if (ldp_frac_has_dot())
		    w++;
		if (i+1<len && isdigit((unsigned char) pict[i+1]))
		{
		    w+=pict[i+1]-'0';
		    i++;
		}
		else
		    w+=5;
		break;
	      case '%': w+=1; break;
	      default: w+=1; break;
	    }
	}
	else
	    w++;
    }
    return w;
}

static int ldp_dtime_qual(const char *pict, size_t len)
{
    int start=TU_YEAR, end=TU_SECOND;

    if (memchr(pict, '%', len))
    {
	size_t i;
	int has_y=0, has_m=0, has_d=0, has_h=0, has_min=0, has_s=0, has_f=0;
	int fqual=TU_F5;

	for (i=0; i+1<len; i++)
	{
	    if (pict[i]!='%')
		continue;
	    switch (pict[++i])
	    {
	      case 'Y':
	      case 'y': has_y=1; break;
	      case 'm':
	      case 'b':
	      case 'B': has_m=1; break;
	      case 'd': has_d=1; break;
	      case 'H':
	      case 'I': has_h=1; break;
	      case 'M': has_min=1; break;
	      case 'S': has_s=1; break;
	      case 'F':
		has_f=1;
		if (i+1<len && pict[i+1]>='1' && pict[i+1]<='5')
		    fqual=TU_F1+(pict[++i]-'1');
		else
		    fqual=TU_F5;
		break;
	      default: break;
	    }
	}
	if (has_y) start=TU_YEAR;
	else if (has_m) start=TU_MONTH;
	else if (has_d) start=TU_DAY;
	else if (has_h) start=TU_HOUR;
	else if (has_min) start=TU_MINUTE;
	else if (has_s) start=TU_SECOND;
	else if (has_f) start=fqual;

	if (has_f) end=fqual;
	else if (has_s) end=TU_SECOND;
	else if (has_min) end=TU_MINUTE;
	else if (has_h) end=TU_HOUR;
	else if (has_d) end=TU_DAY;
	else if (has_m) end=TU_MONTH;
	else end=start;
    }
    return TU_DTENCODE(start, end);
}

static char *ldp_alloc_val(fgw_tsstype **tss, size_t n)
{
    if (tss)
	return fgw_tssmalloc(tss, (int) n);
    return (char *) malloc(n);
}

/*
** frees a compiled pattern
*/
void ldp_patternfree(char *pat)
{
    if (pat)
	free(pat);
}

/*
** compile pattern in executable form
*/
int ldp_patterncomp(char *source, fgw_tsstype **tss, char **dest)
{
    ldp_buf_t out, lit;
    char *t=source, *outmem;
    int rc=0, prev_open_str=0;

    if (!source || !dest)
	return RC_BADPA;
    memset(&out, 0, sizeof(out));
    memset(&lit, 0, sizeof(lit));
    *dest=NULL;

    while (*t)
    {
	if (*t=='\\')
	{
	    char ch;

	    t++;
	    if (!*t)
		break;
	    if (*t=='n')
		ch='\n';
	    else if (*t=='t')
		ch='\t';
	    else
		ch=*t;
	    if (ldp_buf_append(&lit, &ch, 1))
		goto nomem;
	    t++;
	    continue;
	}
	if (*t=='|' || *t=='%' || *t=='[')
	{
	    if (*(t+1)==*t)
	    {
		if (ldp_buf_append(&lit, t, 1))
		    goto nomem;
		t+=2;
		continue;
	    }
	    if (*t=='|')
	    {
		/* flush pending literal; unescaped '|' is a field break */
		if (lit.len)
		{
		    if (ldp_emit_step(&out, LDP_LITERAL, 0, 0,
				      lit.data, (int) lit.len))
			goto nomem;
		    lit.len=0;
		    prev_open_str=0;
		}
		t++;
		continue;
	    }
	    if (*t=='%')
	    {
		char *p=t+1;
		int width=0, base=10, op=0;

		while (*p=='-' || *p=='+' || *p==' ' || *p=='#' || *p=='0')
		    p++;
		while (isdigit((unsigned char) *p))
		{
		    width=width*10+(*p-'0');
		    p++;
		}
		if (*p=='.')
		{
		    p++;
		    while (isdigit((unsigned char) *p))
			p++;
		}
		if (*p && strchr("diouxXeEfgs", *p))
		{
		    switch (*p)
		    {
		      case 's':
			op=LDP_STRING;
			break;
		      case 'e':
		      case 'E':
		      case 'f':
		      case 'g':
			op=LDP_FLOAT;
			break;
		      case 'o':
			op=LDP_INT;
			base=8;
			break;
		      case 'x':
		      case 'X':
			op=LDP_INT;
			base=16;
			break;
		      default:
			op=LDP_INT;
			base=10;
			break;
		    }
		    if (lit.len)
		    {
			if (ldp_emit_step(&out, LDP_LITERAL, 0, 0,
					  lit.data, (int) lit.len))
			    goto nomem;
			lit.len=0;
			prev_open_str=0;
		    }
		    if (prev_open_str)
		    {
			rc=RC_BADPA;
			goto bad;
		    }
		    if (ldp_emit_step(&out, op, width, base, NULL, 0))
			goto nomem;
		    prev_open_str=(op==LDP_STRING && width==0);
		    t=p+1;
		    continue;
		}
		/* unrecognized '%': treat as literal '%' (matches FORMAT) */
		if (ldp_buf_append(&lit, t, 1))
		    goto nomem;
		t++;
		continue;
	    }
	    if (*t=='[')
	    {
		char *q=t+1;
		ldp_buf_t pict;

		memset(&pict, 0, sizeof(pict));
		while (*q)
		{
		    if (*q==']')
		    {
			if (*(q+1)==']')
			{
			    if (ldp_buf_append(&pict, "]", 1))
			    {
				free(pict.data);
				goto nomem;
			    }
			    q+=2;
			    continue;
			}
			break;
		    }
		    if (ldp_buf_append(&pict, q, 1))
		    {
			free(pict.data);
			goto nomem;
		    }
		    q++;
		}
		if (*q==']' && pict.len>0)
		{
		    int op;

		    if (lit.len)
		    {
			if (ldp_emit_step(&out, LDP_LITERAL, 0, 0,
					  lit.data, (int) lit.len))
			{
			    free(pict.data);
			    goto nomem;
			}
			lit.len=0;
			prev_open_str=0;
		    }
		    if (prev_open_str)
		    {
			free(pict.data);
			rc=RC_BADPA;
			goto bad;
		    }
		    op=ldp_classify_pict(pict.data, pict.len);
		    if (ldp_emit_step(&out, op,
				      op==LDP_DTIMEPICT?
					ldp_dtime_width(pict.data, pict.len):
					(op==LDP_NUMPICT &&
					 memchr(pict.data, '<', pict.len)?
					  0: (int) pict.len),
				      0, pict.data, (int) pict.len))
		    {
			free(pict.data);
			goto nomem;
		    }
		    free(pict.data);
		    prev_open_str=0;
		    t=q+1;
		    continue;
		}
		free(pict.data);
		/* unmatched '[': treat as literal '[' */
		if (ldp_buf_append(&lit, t, 1))
		    goto nomem;
		t++;
		continue;
	    }
	}
	if (ldp_buf_append(&lit, t, 1))
	    goto nomem;
	t++;
    }
    if (lit.len)
    {
	if (ldp_emit_step(&out, LDP_LITERAL, 0, 0, lit.data, (int) lit.len))
	    goto nomem;
	lit.len=0;
    }
    if (ldp_emit_step(&out, LDP_END, 0, 0, NULL, 0))
	goto nomem;
    free(lit.data);
    lit.data=NULL;
    if (tss)
    {
	if (!(outmem=fgw_tssmalloc(tss, (int) out.len)))
	    goto nomem;
	memcpy(outmem, out.data, out.len);
	free(out.data);
	*dest=outmem;
    }
    else
	*dest=out.data;
    return 0;

nomem:
    rc=RC_NOMEM;
bad:
    free(out.data);
    free(lit.data);
    return rc;
}

static int ldp_match_lit(const char *lit, int litlen, const char *src,
			 int pos, int *newpos)
{
    int i=0;

    while (i<litlen)
    {
	if (lit[i]=='\n')
	{
	    if (src[pos]=='\0')
		return EAGAIN;
	    if (src[pos]=='\r' && src[pos+1]=='\n')
		pos+=2;
	    else if (src[pos]=='\r' && src[pos+1]=='\0')
		return EAGAIN;
	    else if (src[pos]=='\n')
		pos++;
	    else
		return RC_NOMTC;
	    i++;
	    continue;
	}
	if (src[pos]=='\0')
	    return EAGAIN;
	if (src[pos]!=lit[i])
	    return RC_NOMTC;
	pos++;
	i++;
    }
    *newpos=pos;
    return 0;
}

static int ldp_parse_numpict(const char *pict, int plen, const char *in,
			     exprstack_t *expr, fgw_tsstype **tss)
{
    char numbuf[128];
    int i, j=0, neg=0, open_paren=0, has_dot=0, has_digit=0;

    if (plen>=(int) sizeof(numbuf)-2)
	return RC_NOMTC;
    for (i=0; i<plen; i++)
    {
	unsigned char pc=(unsigned char) pict[i];
	unsigned char ic=(unsigned char) in[i];

	switch (pc)
	{
	  case '#':
	  case '&':
	  case '*':
	  case '<':
	  case '$':
	    if (isdigit(ic))
	    {
		numbuf[j++]=(char) ic;
		has_digit=1;
	    }
	    else if (ic=='-')
		neg=1;
	    else if (ic==' ' || ic=='*' || ic=='$' || ic=='+')
		;
	    else
		return RC_NOMTC;
	    break;
	  case '.':
	    has_dot=1;
	    if (ic=='.')
		numbuf[j++]='.';
	    else if (ic!=' ' && ic!='*')
		return RC_NOMTC;
	    break;
	  case ',':
	    if (ic!=',' && ic!=' ' && ic!='*' && ic!='$')
		return RC_NOMTC;
	    break;
	  case '-':
	    if (ic=='-')
		neg=1;
	    else if (ic!=' ' && ic!='*')
		return RC_NOMTC;
	    break;
	  case '+':
	    if (ic!='+' && ic!=' ' && ic!='*')
		return RC_NOMTC;
	    break;
	  case '(':
	    if (ic=='(')
		open_paren=1;
	    else if (ic!=' ' && ic!='*')
		return RC_NOMTC;
	    break;
	  case ')':
	    if (ic==')' && open_paren)
		neg=1;
	    else if (ic!=' ' && ic!='*')
		return RC_NOMTC;
	    break;
	  default:
	    if (ic!=pc && ic!=' ')
		return RC_NOMTC;
	    break;
	}
    }
    numbuf[j]='\0';
    if (!has_digit)
    {
	rxu_setnull(expr, has_dot? CDECIMALTYPE: CINTTYPE);
	return 0;
    }
    if (has_dot)
    {
	char signedbuf[132];
	fgw_dec_t *dec=(fgw_dec_t *) ldp_alloc_val(tss, sizeof(fgw_dec_t));

	if (!dec)
	    return RC_NOMEM;
	memset(dec, 0, sizeof(*dec));
	if (neg)
	    snprintf(signedbuf, sizeof(signedbuf), "-%s", numbuf);
	else
	    strcpy(signedbuf, numbuf);
	memset(expr, 0, sizeof(*expr));
	expr->type=CDECIMALTYPE;
	expr->val.decimal=dec;
	if (rxu_cvdecimal(expr, signedbuf))
	    return RC_NOMTC;
	return 0;
    }
    else
    {
	char *endp;
	long v=strtol(numbuf, &endp, 10);

	if (*endp!='\0')
	    return RC_NOMTC;
	memset(expr, 0, sizeof(*expr));
	expr->type=CINTTYPE;
	expr->val.intvalue=(int) (neg? -v: v);
	return 0;
    }
}

static int ldp_parse_numpict_var(const char *pict, int plen, const char *src,
				 int pos, int *newpos, exprstack_t *expr,
				 fgw_tsstype **tss)
{
    char numbuf[128];
    int p=pos, j=0, neg=0, open_paren=0, has_digit=0;
    int pict_has_dot=(memchr(pict, '.', (size_t) plen)!=NULL);
    int has_dot=pict_has_dot;

    if (src[p]=='\0')
	return EAGAIN;
    while (src[p]!='\0' && j<(int) sizeof(numbuf)-2)
    {
	unsigned char c=(unsigned char) src[p];

	if (isdigit(c))
	{
	    numbuf[j++]=(char) c;
	    has_digit=1;
	    p++;
	}
	else if (c=='.' && pict_has_dot)
	{
	    numbuf[j++]='.';
	    has_dot=1;
	    p++;
	}
	else if (c==',' && memchr(pict, ',', (size_t) plen))
	    p++;
	else if (c=='$' && memchr(pict, '$', (size_t) plen))
	    p++;
	else if (c=='*' && memchr(pict, '*', (size_t) plen))
	    p++;
	else if (c=='-' && !has_digit && memchr(pict, '-', (size_t) plen))
	{
	    neg=1;
	    p++;
	}
	else if (c=='+' && !has_digit && memchr(pict, '+', (size_t) plen))
	    p++;
	else if (c=='(' && !has_digit && memchr(pict, '(', (size_t) plen))
	{
	    open_paren=1;
	    p++;
	}
	else if (c==')' && open_paren && memchr(pict, ')', (size_t) plen))
	{
	    neg=1;
	    p++;
	    break;
	}
	else
	    break;
    }
    numbuf[j]='\0';
    if (!has_digit)
	return RC_NOMTC;
    if (has_dot)
    {
	char signedbuf[132];
	fgw_dec_t *dec=(fgw_dec_t *) ldp_alloc_val(tss, sizeof(fgw_dec_t));

	if (!dec)
	    return RC_NOMEM;
	memset(dec, 0, sizeof(*dec));
	if (neg)
	    snprintf(signedbuf, sizeof(signedbuf), "-%s", numbuf);
	else
	    strcpy(signedbuf, numbuf);
	memset(expr, 0, sizeof(*expr));
	expr->type=CDECIMALTYPE;
	expr->val.decimal=dec;
	if (rxu_cvdecimal(expr, signedbuf))
	    return RC_NOMTC;
    }
    else
    {
	char *endp;
	long v=strtol(numbuf, &endp, 10);

	if (*endp!='\0')
	    return RC_NOMTC;
	memset(expr, 0, sizeof(*expr));
	expr->type=CINTTYPE;
	expr->val.intvalue=(int) (neg? -v: v);
    }
    *newpos=p;
    return 0;
}

static int ldp_scan_dtime_var(const char *pict, int plen, const char *src,
			      int pos, int *newpos)
{
    int i=0, p=pos;

    while (i<plen)
    {
	if (pict[i]=='%' && i+1<plen)
	{
	    int need=0;
	    char spec=pict[++i];

	    if (spec=='B')
	    {
		int start=p;

		while (isalpha((unsigned char) src[p]))
		    p++;
		if (p==start && src[p]=='\0')
		    return EAGAIN;
		if (p-start<3)
		    return RC_NOMTC;
		i++;
		continue;
	    }
	    if (spec=='%')
	    {
		if (src[p]=='\0')
		    return EAGAIN;
		if (src[p]!='%')
		    return RC_NOMTC;
		p++;
		i++;
		continue;
	    }
	    switch (spec)
	    {
	      case 'Y': need=4; break;
	      case 'b': need=3; break;
	      case 'y':
	      case 'm':
	      case 'd':
	      case 'H':
	      case 'I':
	      case 'M':
	      case 'S':
	      case 'p': need=2; break;
	      case 'F':
		if (ldp_frac_has_dot())
		    need=1;
		if (i+1<plen && isdigit((unsigned char) pict[i+1]))
		    need+=pict[++i]-'0';
		else
		    need+=5;
		break;
	      default: need=1; break;
	    }
	    while (need-->0)
	    {
		if (src[p]=='\0')
		    return EAGAIN;
		p++;
	    }
	    i++;
	    continue;
	}
	if (src[p]=='\0')
	    return EAGAIN;
	if (src[p]!=pict[i])
	    return RC_NOMTC;
	p++;
	i++;
    }
    *newpos=p;
    return 0;
}

static int ldp_all_blank(const char *s, int len)
{
    int i;

    for (i=0; i<len; i++)
	if (s[i]!=' ' && s[i]!='\t')
	    return 0;
    return 1;
}

/*
** given an input string and a compiled pattern, find the next match
*/
int ldp_patternexec(char **patp, char *source, int *currfield,
		    exprstack_t *expr, fgw_tsstype **tss)
{
    ldp_step_t *step;
    int pos;

    if (!patp || !*patp || !source || !currfield || !expr)
	return RC_BADPA;
    step=(ldp_step_t *) *patp;
    pos=*currfield;

    for (;;)
    {
	switch (step->op)
	{
	  case LDP_END:
	    *patp=(char *) step;
	    *currfield=pos;
	    return RC_NOTFOUND;

	  case LDP_LITERAL:
	  {
	    int newpos=pos;
	    int r=ldp_match_lit(LDP_STEP_DATA(step), step->litlen,
				source, pos, &newpos);

	    if (r)
		return r;
	    pos=newpos;
	    step=LDP_STEP_NEXT(step);
	    break;
	  }

	  case LDP_STRING:
	  {
	    char *s;
	    int start=pos, len;

	    if (step->width>0)
	    {
		for (len=0; len<step->width; len++)
		    if (source[pos+len]=='\0')
			return EAGAIN;
		len=step->width;
		pos+=len;
	    }
	    else
	    {
		ldp_step_t *next=LDP_STEP_NEXT(step);

		if (next->op==LDP_LITERAL)
		{
		    int np;

		    while (source[pos]!='\0')
		    {
			int r=ldp_match_lit(LDP_STEP_DATA(next), next->litlen,
					    source, pos, &np);

			if (r==0)
			    break;
			if (r==EAGAIN)
			    return EAGAIN;
			if (source[pos]=='\n' || source[pos]=='\r')
			    return RC_NOMTC;
			pos++;
		    }
		    if (source[pos]=='\0')
			return EAGAIN;
		}
		else
		{
		    while (source[pos]!='\0' &&
			   source[pos]!='\n' && source[pos]!='\r')
			pos++;
		}
		len=pos-start;
	    }
	    if (!(s=ldp_alloc_val(tss, (size_t) len+1)))
		return RC_NOMEM;
	    if (len>0)
		memcpy(s, source+start, (size_t) len);
	    s[len]='\0';
	    memset(expr, 0, sizeof(*expr));
	    expr->type=CSTRINGTYPE;
	    expr->val.string=s;
	    expr->length=(len==0)? -1: 0;
	    *patp=(char *) LDP_STEP_NEXT(step);
	    *currfield=pos;
	    return 0;
	  }

	  case LDP_INT:
	  {
	    char *endp;
	    long v;

	    if (step->width>0)
	    {
		char *tmp;
		int i;

		for (i=0; i<step->width; i++)
		    if (source[pos+i]=='\0')
			return EAGAIN;
		if (ldp_all_blank(source+pos, step->width))
		{
		    rxu_setnull(expr, CINTTYPE);
		    pos+=step->width;
		    *patp=(char *) LDP_STEP_NEXT(step);
		    *currfield=pos;
		    return 0;
		}
		if (!(tmp=(char *) malloc((size_t) step->width+1)))
		    return RC_NOMEM;
		memcpy(tmp, source+pos, (size_t) step->width);
		tmp[step->width]='\0';
		v=strtol(tmp, &endp, step->base);
		if (endp==tmp)
		{
		    free(tmp);
		    return RC_NOMTC;
		}
		while (*endp==' ' || *endp=='\t')
		    endp++;
		if (*endp!='\0')
		{
		    free(tmp);
		    return RC_NOMTC;
		}
		free(tmp);
		pos+=step->width;
	    }
	    else
	    {
		while (source[pos]==' ' || source[pos]=='\t')
		    pos++;
		if (source[pos]=='\0')
		    return EAGAIN;
		v=strtol(source+pos, &endp, step->base);
		if (endp==source+pos)
		    return RC_NOMTC;
		pos=(int) (endp-source);
	    }
	    memset(expr, 0, sizeof(*expr));
	    expr->type=CINTTYPE;
	    expr->val.intvalue=(int) v;
	    *patp=(char *) LDP_STEP_NEXT(step);
	    *currfield=pos;
	    return 0;
	  }

	  case LDP_FLOAT:
	  {
	    char *endp;
	    double v;

	    if (step->width>0)
	    {
		char *tmp;
		int i;

		for (i=0; i<step->width; i++)
		    if (source[pos+i]=='\0')
			return EAGAIN;
		if (ldp_all_blank(source+pos, step->width))
		{
		    rxu_setnull(expr, CDOUBLETYPE);
		    pos+=step->width;
		    *patp=(char *) LDP_STEP_NEXT(step);
		    *currfield=pos;
		    return 0;
		}
		if (!(tmp=(char *) malloc((size_t) step->width+1)))
		    return RC_NOMEM;
		memcpy(tmp, source+pos, (size_t) step->width);
		tmp[step->width]='\0';
		v=strtod(tmp, &endp);
		if (endp==tmp)
		{
		    free(tmp);
		    return RC_NOMTC;
		}
		while (*endp==' ' || *endp=='\t')
		    endp++;
		if (*endp!='\0')
		{
		    free(tmp);
		    return RC_NOMTC;
		}
		free(tmp);
		pos+=step->width;
	    }
	    else
	    {
		while (source[pos]==' ' || source[pos]=='\t')
		    pos++;
		if (source[pos]=='\0')
		    return EAGAIN;
		v=strtod(source+pos, &endp);
		if (endp==source+pos)
		    return RC_NOMTC;
		pos=(int) (endp-source);
	    }
	    memset(expr, 0, sizeof(*expr));
	    expr->type=CDOUBLETYPE;
	    expr->val.real=v;
	    *patp=(char *) LDP_STEP_NEXT(step);
	    *currfield=pos;
	    return 0;
	  }

	  case LDP_NUMPICT:
	  {
	    int i, r;

	    if (step->width==0)
	    {
		int newpos=pos;

		if ((r=ldp_parse_numpict_var(LDP_STEP_DATA(step), step->litlen,
					     source, pos, &newpos, expr, tss)))
		    return r;
		pos=newpos;
	    }
	    else
	    {
		for (i=0; i<step->litlen; i++)
		    if (source[pos+i]=='\0')
			return EAGAIN;
		if ((r=ldp_parse_numpict(LDP_STEP_DATA(step), step->litlen,
					 source+pos, expr, tss)))
		    return r;
		pos+=step->litlen;
	    }
	    *patp=(char *) LDP_STEP_NEXT(step);
	    *currfield=pos;
	    return 0;
	  }

	  case LDP_DATEPICT:
	  {
	    char *tmp, *pict;
	    int i;

	    for (i=0; i<step->litlen; i++)
		if (source[pos+i]=='\0')
		    return EAGAIN;
	    if (ldp_all_blank(source+pos, step->litlen))
	    {
		rxu_setnull(expr, CDATETYPE);
		pos+=step->litlen;
		*patp=(char *) LDP_STEP_NEXT(step);
		*currfield=pos;
		return 0;
	    }
	    if (!(tmp=(char *) malloc((size_t) step->litlen+1)) ||
		!(pict=(char *) malloc((size_t) step->litlen+1)))
	    {
		free(tmp);
		return RC_NOMEM;
	    }
	    memcpy(tmp, source+pos, (size_t) step->litlen);
	    tmp[step->litlen]='\0';
	    memcpy(pict, LDP_STEP_DATA(step), (size_t) step->litlen);
	    pict[step->litlen]='\0';
	    memset(expr, 0, sizeof(*expr));
	    expr->type=CDATETYPE;
	    if (rxu_cvfmtdate(expr, tmp, pict))
	    {
		free(tmp);
		free(pict);
		return RC_NOMTC;
	    }
	    free(tmp);
	    free(pict);
	    pos+=step->litlen;
	    *patp=(char *) LDP_STEP_NEXT(step);
	    *currfield=pos;
	    return 0;
	  }

	  case LDP_DTIMEPICT:
	  {
	    char *tmp, *pict;
	    fgw_dtime_t *dt;
	    int i, w=step->width;

	    if (w==0)
	    {
		int newpos=pos, r;

		if ((r=ldp_scan_dtime_var(LDP_STEP_DATA(step), step->litlen,
					  source, pos, &newpos)))
		    return r;
		w=newpos-pos;
	    }
	    else
	    {
		for (i=0; i<w; i++)
		    if (source[pos+i]=='\0')
			return EAGAIN;
		if (ldp_all_blank(source+pos, w))
		{
		    rxu_setnull(expr, CDTIMETYPE);
		    pos+=w;
		    *patp=(char *) LDP_STEP_NEXT(step);
		    *currfield=pos;
		    return 0;
		}
	    }
	    if (!(dt=(fgw_dtime_t *) ldp_alloc_val(tss, sizeof(fgw_dtime_t))))
		return RC_NOMEM;
	    memset(dt, 0, sizeof(*dt));
	    if (!(tmp=(char *) malloc((size_t) w+1)) ||
		!(pict=(char *) malloc((size_t) step->litlen+1)))
	    {
		free(tmp);
		return RC_NOMEM;
	    }
	    memcpy(tmp, source+pos, (size_t) w);
	    tmp[w]='\0';
	    memcpy(pict, LDP_STEP_DATA(step), (size_t) step->litlen);
	    pict[step->litlen]='\0';
	    memset(expr, 0, sizeof(*expr));
	    expr->type=CDTIMETYPE;
	    expr->val.datetime=dt;
	    dt->dt_qual=ldp_dtime_qual(pict, (size_t) step->litlen);
	    if (rxu_cvfmtdtime(expr, tmp, pict))
	    {
		free(tmp);
		free(pict);
		return RC_NOMTC;
	    }
	    free(tmp);
	    free(pict);
	    pos+=w;
	    *patp=(char *) LDP_STEP_NEXT(step);
	    *currfield=pos;
	    return 0;
	  }

	  default:
	    return RC_BADPA;
	}
    }
}

/*
** skips to EOL or EOF
*/
void ldp_skipline(char **source)
{
    char *s;

    if (!source || !*source)
	return;
    s=*source;
    while (*s && *s!='\n' && *s!='\r')
	s++;
    if (*s=='\r' && *(s+1)=='\n')
	s+=2;
    else if (*s=='\n' || *s=='\r')
	s++;
    *source=s;
}

/*
** parses remainder of pattern setting expressions to NULL
*/
int ldp_patternskip(char **patp, exprstack_t *expr, fgw_tsstype **tss)
{
    ldp_step_t *step;

    if (!patp || !*patp || !expr)
	return RC_BADPA;
    step=(ldp_step_t *) *patp;
    while (step->op==LDP_LITERAL)
	step=LDP_STEP_NEXT(step);
    switch (step->op)
    {
      case LDP_END:
	*patp=(char *) step;
	return RC_NOTFOUND;
      case LDP_INT:
	rxu_setnull(expr, CINTTYPE);
	break;
      case LDP_FLOAT:
	rxu_setnull(expr, CDOUBLETYPE);
	break;
      case LDP_NUMPICT:
	rxu_setnull(expr, memchr(LDP_STEP_DATA(step), '.', (size_t) step->litlen)?
			  CDECIMALTYPE: CINTTYPE);
	break;
      case LDP_DATEPICT:
	rxu_setnull(expr, CDATETYPE);
	break;
      case LDP_DTIMEPICT:
	rxu_setnull(expr, CDTIMETYPE);
	break;
      default:
	rxu_setnull(expr, CSTRINGTYPE);
	break;
    }
    *patp=(char *) LDP_STEP_NEXT(step);
    return 0;
}

/*
** just in case the dynamic loader code erroneusly decides to set a connection
*/
static void ldp_setconnection(char *host, char *name, ca_t *ca, char *private_area)
{
}

/*
**  opens stream
*/
static void ldp_prepare(fgw_stmttype *st, char *query)
{
    fgw_streamtype *st_p;

    if (st && st->curstate==ST_UNINITIALIZED &&
        (st_p=(fgw_streamtype *) st->sqlstmt))
    {
	memset(st->ca, 0, sizeof(ca_t));
	if (st->stream)
	{
	    if (!st->stream->fd_entry.signature)
		st->stream->fd_entry.signature=st->st_entry.signature;

            /* automatic reallocation */
	    st->stream->fd_linelen=0;
	    if (st->blocksize>st->stream->fd_bufinc)
		st->stream->fd_bufinc=st->blocksize;
	}
	else
	{
	    st->ca->sqlcode=errno; /* FIXME internal error */
	    return;
	}
	st->curstate=ST_DECLARED;
    }
    else if (st)
        st->ca->sqlcode=RC_INSID;
}

/*
** returns field count in stream buffer
*/
static int ldp_counttokens(fgw_stmttype *st_p)
{
    return ((fgw_streamtype *) st_p->sqlstmt)->fields;
}

/*
**  instantiate stmt structure
*/
int ldp_newstatement(fgw_stmttype *st, char *d)
{
    fgw_streamtype *st_p;
    int r;

    if ((st_p=(fgw_streamtype *) malloc(sizeof(fgw_streamtype)))!=NULL)
    {
	memset(st_p, 0, sizeof(fgw_streamtype));
	st->sqlstmt=st_p;
	st->source=&ldpsrc;
	if (r=ldp_patterncomp(d, NULL, &st_p->pattern))
	{
	    st->sqlstmt=NULL;
	    free(st_p);
	    return r;
	}
	return 0;
    }
    return RC_NOMEM;
}

/*
**  free used resources
*/
static void ldp_freestatement(fgw_stmttype *st, int clean)
{
    fgw_streamtype *st_p;

    if (st && (st_p=(fgw_streamtype *) st->sqlstmt))
    {
	fgw_tssdrop(&st_p->valhead);
	if (st_p->exprlist)
	    free(st_p->exprlist);
	if (st->stream && (st->stream->fd_entry.signature & SS_INTERNAL) &&
	    st->stream->fd_buf && st_p->scanstart>0)
	{
	    int rem=st->stream->fd_buflen-st_p->scanstart;

	    if (rem>0)
		fgw_move(st->stream->fd_buf,
			 st->stream->fd_buf+st_p->scanstart, rem);
	    else
		rem=0;
	    st->stream->fd_buflen=rem;
	}
	if (st->stream && st->stream->fd_entry.signature>0 &&
	    !(st->stream->fd_entry.signature & SS_INTERNAL))
	    fgw_fdclose(st->stream);
	ldp_patternfree(st_p->pattern);
	free(st_p);
    }
}

/*
**  loads next line from stream
*/
#define NEXTMATCH (st_p->scanstart)
static void ldp_nextrow(fgw_stmttype *st)
{
    fgw_streamtype *st_p;
    fgw_fdesc *fd_p;
    char *nextpattern;
    int lastmatch, needmore;
    int fieldcount=0;
    exprstack_t *e, expr;
    char *buf;
    int r;

    if (!st)
	return;
    else if (!(st_p=(fgw_streamtype *) st->sqlstmt))
    {
	st->ca->sqlcode=RC_INSID;
	return;
    }
    else if (st->curstate<ST_DECLARED)
    {
	st->ca->sqlcode=RC_NDECL;
	return;
    }
    memset(st->ca, 0, sizeof(ca_t));
    fd_p=st->stream;
    st->lastrowlen=0;			/* ditch previous reject row */
    fgw_tssdrop(&st_p->valhead);
/*
** the last row is still in memory to allow ldp_nexttoken() to return
** meaningful values. check if we need space and get rid of it now
*/
    if (st_p->exprlist || NEXTMATCH)
    {
        if (NEXTMATCH>fd_p->fd_bufsize/2)
        {
            fd_p->fd_buflen-=NEXTMATCH;
            fgw_move(fd_p->fd_buf, fd_p->fd_buf+NEXTMATCH, fd_p->fd_buflen);
            NEXTMATCH=0;
        }
    }
    else
	st->curstate=ST_NEWLYOPENED;
    nextpattern=st_p->pattern;
/*
** external loop
*/
    for (;;)
    {
	needmore=0;
/*
** while there is something to process
*/
	if (fd_p->fd_buflen-NEXTMATCH>0)
	{
/*
** look for next field
*/
	    lastmatch=NEXTMATCH;
	    if (!(r=ldp_patternexec(&nextpattern, fd_p->fd_buf,
			    &NEXTMATCH, &expr, &st_p->valhead)))
	    {
		fieldcount++;
/*
** still counting input fields: have to reallocate expression buffer
*/
		if (fieldcount>st_p->max)
		{
		    if (!(buf=realloc(st_p->exprlist, sizeof(exprstack_t)*
							fieldcount)))
		    {
			st->ca->sqlcode=RC_NOMEM;
			return;
		    }
		    st_p->exprlist=(exprstack_t *) buf;
		    st_p->max=fieldcount;
		    e=st_p->exprlist+fieldcount-1;
		}
		else
		    e=st_p->exprlist+fieldcount-1;
		memcpy(e, &expr, sizeof(exprstack_t));
		rqx_rejcopy(st, fd_p->fd_buf+lastmatch, NEXTMATCH-lastmatch);
		continue;
	    }
/*
** we're done
*/
	    else if (r==RC_NOTFOUND)
	    {
		if (fieldcount)
		{
		    /* consume optional CR and/or LF at end of row */
		    int eol=NEXTMATCH;

		    if (fd_p->fd_buf[eol]=='\r' && fd_p->fd_buf[eol+1]=='\n')
			eol+=2;
		    else if (fd_p->fd_buf[eol]=='\r' || fd_p->fd_buf[eol]=='\n')
			eol++;
		    if (eol>NEXTMATCH)
		    {
			rqx_rejcopy(st, fd_p->fd_buf+NEXTMATCH, eol-NEXTMATCH);
			NEXTMATCH=eol;
		    }
		    st->curstate=ST_OPENED;
		    st_p->fields=fieldcount;
		    return;
		}
		else if (st_p->eof)
		{
		    st->ca->sqlcode=RC_NOTFOUND;
		    return;
		}
		else
		{
		    st->ca->sqlcode=RC_NOTFOUND;
		    return;
		}
	    }
/*
** we may have not had enough input to get to the next pattern, in which
** case, read more and try again; any other error, get out!
*/
	    else if (r==EAGAIN)
		needmore=1;
	    else
	    {
		char *eol=fd_p->fd_buf+NEXTMATCH;

		ldp_skipline(&eol);
		rqx_rejcopy(st, fd_p->fd_buf+lastmatch,
			    (int) (eol-(fd_p->fd_buf+lastmatch)));
		NEXTMATCH=(int) (eol-fd_p->fd_buf);
		st->ca->sqlcode=r;
		return;
	    }
	}
/*
** need to read some more & maybe realloc buffer
*/
	if (st_p->eof)
	    r=0;
	else if ((r=fgw_fdread(st->stream))<0)
	{
	    st->ca->sqlcode=errno;
	    return;
	}
/*
** nothing more to read
*/
	if (r==0)
	{
	    st_p->eof=1;
	    if (fieldcount)
	    {
		ldp_step_t *step=(ldp_step_t *) nextpattern;

		/* allow final row to end at EOF without trailing newline */
		if (step->op==LDP_END ||
		    (step->op==LDP_LITERAL && step->litlen==1 &&
		     LDP_STEP_DATA(step)[0]=='\n' &&
		     LDP_STEP_NEXT(step)->op==LDP_END))
		{
		    st->curstate=ST_OPENED;
		    st_p->fields=fieldcount;
		    return;
		}
		st->ca->sqlcode=RC_NOMTC;
		return;
	    }
	    if (needmore)
		st->ca->sqlcode=RC_NOMTC;
	    else
		st->ca->sqlcode=RC_NOTFOUND;
	    return;
	}
    }
}

/*
** returns next field in stream buffer
*/
static exprstack_t *ldp_nexttoken(int field, fgw_stmttype *st_p)
{
    exprstack_t *e;

    if (field>=((fgw_streamtype *) st_p->sqlstmt)->fields)
	return NULL;
    e=((fgw_streamtype *) st_p->sqlstmt)->exprlist+field;
    return e;
}
