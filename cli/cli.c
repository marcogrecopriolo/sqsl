/*
	CLI.c  -  sample SQSL command line interface application

	The Structured Query Scripting Language
	Copyright (C) 1992-2026 Marco Greco (marcogrecopriolo@gmail.com)

	Initial release: Apr 04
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
	Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
*/

#include <ctype.h>
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cexpc.h"
#include "cfioc.h"
#include "crqxp.h"
#include "crxuc.h"
#include "csqpc.h"
#include "csqrc.h"
#ifdef NT
#include <conio.h>
#elif defined(HAVE_TERMIOS_H)
#include <termios.h>
#elif defined(HAVE_TERMIO_H)
#include <termio.h>
#ifdef HAVE_SYS_IOCTL_H
#include <sys/ioctl.h>
#endif
#endif

/*
 * this is sloppy, but given the use that we make of readline, going through
 * all the hoops of discovering an installed (vs just built) library plus
 * all possible variations of header locations was too much of a hassle
 */
#ifdef READLINE_LIBRARY
extern char *readline(char *p);
extern int rl_variable_bind(char *variable, char *value);
extern void add_history(char *command);
#endif

/*
 * Ditto. Not going to have a header file for one forward declaration
 */
extern char *parse_args(int argc, char **argv, fgw_loc_t *vars, int *w, int *is_html);

#define ERRMSGSZ 256

/*
 * the actual beast
 */
int main(int argc, char **argv)
{
    execinfo_t execinfo;
    fgw_loc_t vars, txtvar, q;
    fgw_fdesc *ifd;
    char *inf;
    int cnt=1;
    int dorc=1;
    int ofd;
    int flags=K_isbatch|K_verbose|K_dml|K_noconf|K_preserve;
    int is_html = 0;
    int width;
    int r;

    memset(&vars, 0, sizeof(vars));
    vars.loc_loctype=LOCMEMORY;
    vars.loc_indicator=-1;
    memset(&txtvar, 0, sizeof(txtvar));
    txtvar.loc_loctype=LOCMEMORY;
    txtvar.loc_indicator=-1;
    memset(&q, 0, sizeof(txtvar));
    q.loc_loctype=LOCMEMORY;
    q.loc_indicator=-1;
    inf=parse_args(argc, argv, &vars, &width, &is_html);
    if ((ofd=fgw_addfd(1, read, write, close))==-1)
    {
	fprintf(stderr, "cannot register stdout: probable lack of memory\n");
	exit(1);
    }
/*
 * ignoring SIGINT should work on NT too
 */
    signal(SIGINT, SIG_IGN);
/*
 * interactive
 */
    if (!inf)
    {
	char prompt[30], *c, *c1;

	flags|=K_quit|K_preserve;
	flags&=~K_isbatch;
/*
 * remove directory prefix and extension from program name
 */
	c=strrchr(argv[0], '/');
#ifdef NT
	if ((c1=strrchr(argv[0], '\\')) && (!c || (c && c1>c)))
	    c=c1;
#endif
	if (c)
	    c++;
	else
	    c=argv[0];
	sprintf(prompt, "%.27s> ", c);
	if (c=strchr((char *) &prompt, '.'))
	    strcpy (c, "> ");

/* FIXME: change in between vi and emacs modes */
#ifdef READLINE_LIBRARY
	rl_variable_bind("editing-mode", "emacs"); 
#endif
	while (1)
	{
	    char *bp, *c;

/*
 * query user
 */
#ifndef READLINE_LIBRARY
	    char buff[200];

	    printf(prompt);
	    if (fgets(bp=(char *) &buff, sizeof(buff)-1, stdin))
	    {
#else
	    if (bp=readline(prompt))
	    {
		if (*bp)
		    add_history(bp);
#endif
/*
 * service bang
 * FIXME: this should be more sofisticated, eg skip blanks, remove trailer
 *	  [CR]LF. Also we should handle a lone !, rather than forcing the
 *	  user to !exec $SHELL. But then, Informix GA apps don't, so why
 *	  should I bother?
 */
		if (*bp=='!')
		    system(bp+1);
/*
 * service request
 */
		else
		{
		    if ((r=fgw_sqlexec(bp, strlen(bp), ofd, flags, WIDTH_DEFAULT,
					&vars, &txtvar, &execinfo))==RC_QUIT) {
			fgw_sqlrelease(&vars);
			exit(0);
		    }
		    if (r)
		    {
			char errmsg[ERRMSGSZ];

			fgw_errmsg(r, &execinfo.errorinfo, (char *) errmsg, sizeof(errmsg));
			fprintf(stderr, "\n%s\n\n", errmsg);
		    }
		}
	    }
	    else
	    {
		fgw_sqlrelease(&vars);
		exit(0);
	    }
	}
    }
/*
 * Standard input
 */
    else if (!strcmp(inf, "-"))
    {
	int i;

	if ((i=fgw_addfd(0, read, write, close))==-1)
	{
	    fprintf(stderr, "cannot register stdin: probable lack of memory\n");
	    exit(1);
	}
	ifd=fgw_findfd(i, 0);
    }
/*
 * File
 */
    else if (!(ifd=fgw_fileopen(inf, "r")))
    {
	fprintf(stderr, "error %i while opening %s\n", errno, argv[1]);
	exit(1);
    }
    fgw_blobread(ifd->fd_entry.int_id, &q);
    fgw_fdclose(ifd);
/*
 * process query
 */
    flags|=is_html;
    r=fgw_sqlexec(q.loc_buffer, q.loc_size, ofd, flags, width, &vars, &txtvar, &execinfo);
    if (r)
    {
	char errmsg[ERRMSGSZ];

	fgw_errmsg(r, &execinfo.errorinfo, (char *) errmsg, sizeof(errmsg));
	fprintf(stderr, "\n%s\n\n", errmsg);
	exit(1);
    }
    exit(0);
}

/*
** runner user interface helpers
*/
typedef struct
{
    char *code;
    char *desc;
} pickitem_t;

typedef struct
{
    pickitem_t *items;
    int count;
    int cap;
} picklist_t;

static char *dup_substr(const char *s, size_t n)
{
    char *p=(char *) malloc(n+1);

    if (p)
    {
	memcpy(p, s, n);
	p[n]='\0';
    }
    return p;
}

static void picklist_free(picklist_t *list)
{
    int i;

    for (i=0; i<list->count; i++)
    {
	free(list->items[i].code);
	free(list->items[i].desc);
    }
    free(list->items);
    list->items=NULL;
    list->count=0;
    list->cap=0;
}

static int picklist_add(picklist_t *list, const char *code, size_t codelen,
			const char *desc, size_t desclen)
{
    if (list->count==list->cap)
    {
	int newcap=list->cap? list->cap*2: 16;
	pickitem_t *tmp=(pickitem_t *) realloc(list->items, newcap*sizeof(pickitem_t));

	if (!tmp)
	    return RC_NOMEM;
	list->items=tmp;
	list->cap=newcap;
    }
    list->items[list->count].code=code? dup_substr(code, codelen): NULL;
    list->items[list->count].desc=dup_substr(desc, desclen);
    if ((code && !list->items[list->count].code) || !list->items[list->count].desc)
    {
	free(list->items[list->count].code);
	free(list->items[list->count].desc);
	return RC_NOMEM;
    }
    list->count++;
    return 0;
}

static int read_cli_line(char *buf, int size, int hidden)
{
    int len=0;

    if (size<=0)
	return RC_NOMEM;
#ifdef NT
    if (hidden)
    {
	for (;;)
	{
	    int ch=_getch();

	    if (ch==3)
	    {
		fputc('\n', stderr);
		return RC_UINTR;
	    }
	    if (ch=='\r' || ch=='\n')
	    {
		fputc('\n', stderr);
		break;
	    }
	    if (ch=='\b' || ch==127)
	    {
		if (len>0)
		    len--;
	    }
	    else if (ch==0 || ch==0xe0)
	    {
		/* discard extended key scan code */
		(void) _getch();
	    }
	    else if (len<size-1)
	    {
		buf[len++]=(char) ch;
	    }
	}
	buf[len]='\0';
	return 0;
    }
    if (!fgets(buf, size, stdin))
	return RC_UINTR;
#elif defined(HAVE_TERMIOS_H)
    {
	struct termios oldt, newt;
	int restored=1;

	if (hidden && tcgetattr(0, &oldt)==0)
	{
	    newt=oldt;
	    newt.c_lflag&=~ECHO;
	    if (tcsetattr(0, TCSANOW, &newt)==0)
		restored=0;
	}
	if (!fgets(buf, size, stdin))
	{
	    if (!restored)
	    {
		tcsetattr(0, TCSANOW, &oldt);
		fputc('\n', stderr);
	    }
	    return RC_UINTR;
	}
	if (!restored)
	{
	    tcsetattr(0, TCSANOW, &oldt);
	    fputc('\n', stderr);
	}
    }
#elif defined(HAVE_TERMIO_H)
    {
	struct termio oldt, newt;
	int restored=1;

	if (hidden && ioctl(0, TCGETA, &oldt)==0)
	{
	    newt=oldt;
	    newt.c_lflag&=~ECHO;
	    if (ioctl(0, TCSETA, &newt)==0)
		restored=0;
	}
	if (!fgets(buf, size, stdin))
	{
	    if (!restored)
	    {
		ioctl(0, TCSETA, &oldt);
		fputc('\n', stderr);
	    }
	    return RC_UINTR;
	}
	if (!restored)
	{
	    ioctl(0, TCSETA, &oldt);
	    fputc('\n', stderr);
	}
    }
#else
    if (!fgets(buf, size, stdin))
	return RC_UINTR;
#endif
    len=(int) strlen(buf);
    if (len>0 && buf[len-1]=='\n')
    {
	buf[--len]='\0';
	if (len>0 && buf[len-1]=='\r')
	    buf[--len]='\0';
    }
    else if (len==size-1)
    {
	int ch;

	while ((ch=getchar())!='\n' && ch!=EOF)
	    ;
    }
    return 0;
}

static void print_prompt(const char *txt)
{
    size_t l=txt? strlen(txt): 0;

    fprintf(stderr, "\n%s", txt? txt: "");
    if (l>0)
    {
	char last=txt[l-1];

	if (!isspace((unsigned char) last) && last!=':' && last!='?')
	    fputs(": ", stderr);
	else if (!isspace((unsigned char) last))
	    fputc(' ', stderr);
    }
    fflush(stderr);
}

static char *trim_span(char *s, size_t *outlen)
{
    char *e;

    while (*s && isspace((unsigned char) *s))
	s++;
    e=s+strlen(s);
    while (e>s && isspace((unsigned char) *(e-1)))
	e--;
    *e='\0';
    *outlen=(size_t) (e-s);
    return s;
}

static int load_stream_items(fgw_fdesc *sd, int coded, picklist_t *list)
{
    char *content=NULL;
    size_t total=0, cap=0;
    int r, rc=0;
    char *line, *next;

    sd->fd_linelen=0;
    while ((r=fgw_fdread(sd))>0)
    {
	if (total+(size_t) r+1>cap)
	{
	    size_t newcap=cap? cap*2: 4096;
	    char *tmp;

	    while (newcap<total+(size_t) r+1)
		newcap*=2;
	    tmp=(char *) realloc(content, newcap);
	    if (!tmp)
	    {
		free(content);
		return RC_NOMEM;
	    }
	    content=tmp;
	    cap=newcap;
	}
	memcpy(content+total, sd->fd_buf, (size_t) r);
	total+=(size_t) r;
	content[total]='\0';
	sd->fd_buflen=0;
    }
    if (r<0)
    {
	rc=errno;
	free(content);
	return rc;
    }
    if (!content)
	return 0;

    line=content;
    while (line)
    {
	char *hash;
	size_t llen;

	next=strchr(line, '\n');
	if (next)
	    *next++='\0';
	if ((hash=strchr(line, '#')))
	    *hash='\0';
	line=trim_span(line, &llen);
	if (llen>0)
	{
	    if (coded)
	    {
		char *p=line;

		while (*p && !isspace((unsigned char) *p))
		    p++;
		if (*p)
		{
		    size_t codelen=(size_t) (p-line), desclen;
		    char *desc;

		    *p++='\0';
		    desc=trim_span(p, &desclen);
		    if (codelen>0 && desclen>0 &&
			(rc=picklist_add(list, line, codelen, desc, desclen)))
			break;
		}
	    }
	    else if ((rc=picklist_add(list, NULL, 0, line, llen)))
		break;
	}
	line=next;
    }
    free(content);
    return rc;
}

static int load_picklist_items(int tok, const char *txt, int coded, picklist_t *list)
{
    int rc=0;

    if (!txt)
	return RC_NDATA;
    switch (tok)
    {
      case TOK_READ:
      {
	char *copy=dup_substr(txt, strlen(txt));
	char *filename=copy;

	if (!copy)
	    return RC_NOMEM;
	while (*filename)
	{
	    char *space;
	    fgw_fdesc *sd;

	    while (*filename && strchr(" \t\n\r", *filename))
		filename++;
	    if (!*filename)
		break;
	    if ((space=strpbrk(filename, " \t\n\r")))
		*space='\0';
	    if (!(sd=fgw_fileopen(filename, "r")))
	    {
		rc=errno;
		break;
	    }
	    rc=load_stream_items(sd, coded, list);
	    fgw_fdclose(sd);
	    if (rc || !space)
		break;
	    filename=space+1;
	}
	free(copy);
	break;
      }
      case TOK_EXEC:
      {
	char *cmd=dup_substr(txt, strlen(txt));
	fgw_fdesc *sd;

	if (!cmd)
	    return RC_NOMEM;
	sd=fgw_pipeopen(cmd, "r");
	free(cmd);
	if (!sd)
	    return errno;
	rc=load_stream_items(sd, coded, list);
	fgw_fdclose(sd);
	break;
      }
      case TOK_SELECT:
      {
	fgw_stmttype *stmt=rqx_newstatement(NULL);
	char *query;

	if (!stmt)
	    return RC_NOMEM;
	query=dup_substr(txt, strlen(txt));
	if (!query)
	{
	    rqx_freestatement(stmt);
	    return RC_NOMEM;
	}
	rqx_setstmtcon(stmt, rqx_getconnection(), NULL, NULL);
	rqx_prepare(stmt, query);
	free(query);
	rc=stmt->ca->sqlcode;
	if (!rc)
	{
	    if (stmt->curstate==ST_EXECUTABLE)
		rc=RC_NDECL;
	    else
	    {
		char cbuf[30];

		for (;;)
		{
		    exprstack_t *e1;
		    char *s1, *trimmed1;
		    size_t l1;

		    rqx_nextrow(stmt);
		    rc=stmt->ca->sqlcode;
		    if (rc)
		    {
			if (rc==RC_NOTFOUND && list->count>0)
			    rc=0;
			break;
		    }
		    if (!(e1=rqx_nexttoken(0, stmt)))
		    {
			rc=RC_CRNGE;
			break;
		    }
		    {
			const char *t1=rxu_tostring(e1, cbuf, NULL);

			s1=dup_substr(t1, strlen(t1));
		    }
		    if (!s1)
		    {
			rc=RC_NOMEM;
			break;
		    }
		    trimmed1=trim_span(s1, &l1);
		    if (coded)
		    {
			exprstack_t *e2=rqx_nexttoken(1, stmt);
			char *s2, *trimmed2;
			size_t l2;

			if (!e2)
			{
			    free(s1);
			    rc=RC_CRNGE;
			    break;
			}
			{
			    const char *t2=rxu_tostring(e2, cbuf, NULL);

			    s2=dup_substr(t2, strlen(t2));
			}
			if (!s2)
			{
			    free(s1);
			    rc=RC_NOMEM;
			    break;
			}
			trimmed2=trim_span(s2, &l2);
			if (l1>0 && l2>0)
			    rc=picklist_add(list, trimmed1, l1, trimmed2, l2);
			free(s1);
			free(s2);
			if (rc)
			    break;
		    }
		    else
		    {
			if (l1>0)
			    rc=picklist_add(list, NULL, 0, trimmed1, l1);
			free(s1);
			if (rc)
			    break;
		    }
		}
	    }
	}
	rqx_freestatement(stmt);
	break;
      }
      default:
	return RC_EXSTX;
    }
    return rc;
}

static int parse_selection(const char *input, int count, int multi, unsigned char *selected)
{
    const char *p=input;

    memset(selected, 0, (size_t) count);
    while (*p && isspace((unsigned char) *p))
	p++;
    if (!*p)
    {
	selected[0]=1;
	return 1;
    }
    if (!multi)
    {
	char *end;
	long v=strtol(p, &end, 10);

	while (*end && isspace((unsigned char) *end))
	    end++;
	if (end==p || *end || v<1 || v>count)
	    return 0;
	selected[v-1]=1;
	return 1;
    }
    while (*p)
    {
	char *end;
	long start, stop, i;

	while (*p && (isspace((unsigned char) *p) || *p==','))
	    p++;
	if (!*p)
	    break;
	start=strtol(p, &end, 10);
	if (end==p || start<1 || start>count)
	    return 0;
	p=end;
	while (*p && isspace((unsigned char) *p))
	    p++;
	stop=start;
	if (*p=='-')
	{
	    p++;
	    while (*p && isspace((unsigned char) *p))
		p++;
	    stop=strtol(p, &end, 10);
	    if (end==p || stop<start || stop>count)
		return 0;
	    p=end;
	}
	for (i=start; i<=stop; i++)
	    selected[i-1]=1;
	while (*p && isspace((unsigned char) *p))
	    p++;
	if (*p && *p!=',')
	{
	    if (!isdigit((unsigned char) *p))
		return 0;
	}
	else if (*p==',')
	    p++;
    }
    {
	int i, any=0;

	for (i=0; i<count; i++)
	    if (selected[i])
		any=1;
	return any;
    }
}

static int format_selection(const picklist_t *list, const unsigned char *selected,
			    int coded, const char *sep, const char *quotes,
			    char *e_buf, int maxsize, int *outlen)
{
    char qopen='\0', qclose='\0';
    size_t seplen=sep? strlen(sep): 0;
    size_t pos=0;
    int i, first=1;

    if (quotes && quotes[0])
    {
	qopen=quotes[0];
	qclose=quotes[1]? quotes[1]: qopen;
    }
    for (i=0; i<list->count; i++)
    {
	const char *val;
	size_t vlen, need;

	if (!selected[i])
	    continue;
	val=coded? list->items[i].code: list->items[i].desc;
	vlen=strlen(val);
	need=(!first? seplen: 0)+(qopen? 1: 0)+vlen+(qclose? 1: 0);
	if (pos+need>=(size_t) maxsize)
	    return RC_NOMEM;
	if (!first && seplen>0)
	{
	    memcpy(e_buf+pos, sep, seplen);
	    pos+=seplen;
	}
	if (qopen)
	    e_buf[pos++]=qopen;
	memcpy(e_buf+pos, val, vlen);
	pos+=vlen;
	if (qclose)
	    e_buf[pos++]=qclose;
	first=0;
    }
    e_buf[pos]='\0';
    *outlen=(int) pos;
    return 0;
}

/*
** runner user interface
**
** display no of affected rows
*/
void sqsl_numrows(int rows, execinfo_t *execinfo)
{
    fprintf(stderr, "\nRows processed: %i\n\n", rows);
}

/*
**  confirm database operation
*/
int sqsl_asktouch(int touch, execinfo_t *execinfo)
{
    char buf[32];

    if (touch==K_dml+K_noconf)
	return 1;
    if (touch==K_dml)
    {
	fprintf(stderr, "\nExecute database modification statement? [y/N]: ");
	fflush(stderr);
	if (read_cli_line(buf, sizeof(buf), 0)!=0)
	    return 0;
	return (buf[0]=='y' || buf[0]=='Y');
    }
    fprintf(stderr, "\nDatabase modification is not permitted.\n");
    return 0;
}

/*
**  expansion facility prompt/passwd functionality
*/
int sqsl_promptpasswd(int tok, int opts, char *txt,
		      char *e_buf, int *len, int verbose, execinfo_t *execinfo)
{
    char *prompt;
    int rc;

    if (!e_buf || !len || *len<=0)
	return RC_NOMEM;
    /* cexpc.c may pass the same buffer for txt and e_buf */
    prompt=dup_substr(txt? txt: "", txt? strlen(txt): 0);
    if (!prompt)
	return RC_NOMEM;
    print_prompt(prompt);
    free(prompt);
    rc=read_cli_line(e_buf, *len, tok==TOK_PASSWD);
    if (rc)
	return rc;
    *len-=(int) strlen(e_buf);
    return 0;
}

/*
** expansion facility pick list functionality
*/
int sqsl_picklist(int tok, int opts, char *txt, char *e_buf,
		  int *len, char *sep, char *quotes, int verbose, execinfo_t *execinfo)
{
    int coded=(opts & TOK_CODED)!=0;
    int multi=(opts & TOK_MULTI)!=0;
    picklist_t list={NULL, 0, 0};
    unsigned char *selected=NULL;
    int rc, i, width=1, n, outlen=0;
    char input[256];

    if (!e_buf || !len || *len<=0)
	return RC_NOMEM;
    rc=load_picklist_items(tok, txt, coded, &list);
    if (rc)
    {
	picklist_free(&list);
	return rc;
    }
    if (list.count==0)
    {
	picklist_free(&list);
	return RC_NDATA;
    }
    selected=(unsigned char *) calloc((size_t) list.count, 1);
    if (!selected)
    {
	picklist_free(&list);
	return RC_NOMEM;
    }
    if (list.count==1)
    {
	selected[0]=1;
	rc=format_selection(&list, selected, coded, sep, quotes, e_buf, *len, &outlen);
	free(selected);
	picklist_free(&list);
	if (!rc)
	    *len-=outlen;
	return rc;
    }
    for (n=list.count; n>=10; n/=10)
	width++;
    fprintf(stderr, "\n%s:\n",
	    multi? "Select one or more items (e.g. 1,3 or 1-3)": "Select an item");
    for (i=0; i<list.count; i++)
    {
	if (coded)
	    fprintf(stderr, "  %*d) %s  %s\n", width, i+1,
		    list.items[i].code, list.items[i].desc);
	else
	    fprintf(stderr, "  %*d) %s\n", width, i+1, list.items[i].desc);
    }
    for (;;)
    {
	fprintf(stderr, "Enter selection [1] (or 'q' to cancel): ");
	fflush(stderr);
	rc=read_cli_line(input, sizeof(input), 0);
	if (rc)
	{
	    free(selected);
	    picklist_free(&list);
	    return rc;
	}
	{
	    size_t ilen;
	    char *trimmed=trim_span(input, &ilen);

	    if (ilen==1 && (trimmed[0]=='q' || trimmed[0]=='Q'))
	    {
		free(selected);
		picklist_free(&list);
		return RC_UINTR;
	    }
	    if (!parse_selection(trimmed, list.count, multi, selected))
	    {
		fprintf(stderr, "Invalid selection. Enter a number between 1 and %d%s.\n",
			list.count, multi? " (comma-separated or ranges like 1-3)": "");
		continue;
	    }
	}
	rc=format_selection(&list, selected, coded, sep, quotes, e_buf, *len, &outlen);
	if (rc==RC_NOMEM)
	{
	    fprintf(stderr, "Selection too large for expansion buffer.\n");
	    continue;
	}
	break;
    }
    free(selected);
    picklist_free(&list);
    if (!rc)
	*len-=outlen;
    return rc;
}
