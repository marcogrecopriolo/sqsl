/*
	CRXUC.c  -  Expression stack utilities

	The 4glWorks application framework
	The Structured Query Scripting Language
	Copyright (C) 1992-2026 Marco Greco (marcogrecopriolo@gmail.com)

	Initial release: Mar 00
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

/* FIXME - no documented way to include esql/c prototypes */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ccmpc.h"
#include "coslc.h"
#include "ccmnc.h"
#include "csqpc.h"
#include "csqrc.h"
#include "csqec.h"
#include "crxuc.h"

#ifndef USE_INFORMIX
#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdint.h>
#include <time.h>
#include <pgtypes_date.h>
#include <pgtypes_numeric.h>
#include <pgtypes_interval.h>
#include <pgtypes_timestamp.h>

/*
** PostgreSQL-backed scalar operations
*/
#define SQSL_PG_EPOCH 36525
#define SQSL_USEC INT64_C(1000000)
#define SQSL_DAY_USEC (86400*SQSL_USEC)

static void pg_number(fgw_dec_t *d, numeric *n)
{
    n->ndigits=d->ndigits;
    n->weight=d->weight;
    n->rscale=d->rscale;
    n->dscale=d->dscale;
    n->sign=d->sign;
    n->buf=NULL;
    n->digits=d->digits;
}

static void pg_decimal(numeric *n, fgw_dec_t *d)
{
    int i;

    memset(d, 0, sizeof(*d));
    d->ndigits=n->ndigits>FGW_DEC_DIGITS? FGW_DEC_DIGITS: n->ndigits;
    d->weight=n->weight;
    d->rscale=n->rscale;
    d->dscale=n->dscale;
    d->sign=n->sign;
    if (d->ndigits)
	memcpy(d->digits, n->digits, d->ndigits);
    if (n->ndigits>d->ndigits && n->digits[d->ndigits]>=5)
    {
	for (i=d->ndigits-1; i>=0 && d->digits[i]==9; i--)
	    d->digits[i]=0;
	if (i>=0)
	    d->digits[i]++;
	else
	{
	    d->digits[0]=1;
	    d->weight++;
	}
    }
    if (n->ndigits>d->ndigits && d->dscale>d->ndigits-d->weight-1)
	d->dscale=d->ndigits>d->weight? d->ndigits-d->weight-1: 0;
}

static int deccvasc(char *s, int len, fgw_dec_t *d)
{
    numeric *n;
    char *p=malloc((size_t) len+1);

    if (!p)
	return RC_NOMEM;
    memcpy(p, s, len);
    p[len]='\0';
    n=PGTYPESnumeric_from_asc(p, NULL);
    free(p);
    if (!n)
	return RC_ERANG;
    pg_decimal(n, d);
    PGTYPESnumeric_free(n);
    return 0;
}

static int pg_decimal_from(numeric *n, int rc, fgw_dec_t *d)
{
    if (!rc)
	pg_decimal(n, d);
    PGTYPESnumeric_free(n);
    return rc? RC_ERANG: 0;
}

static int deccvint(int i, fgw_dec_t *d)
{
    numeric *n=PGTYPESnumeric_new();

    return n? pg_decimal_from(n, PGTYPESnumeric_from_int(i, n), d): RC_NOMEM;
}

static int deccvdbl(double v, fgw_dec_t *d)
{
    numeric *n=PGTYPESnumeric_new();

    return n? pg_decimal_from(n, PGTYPESnumeric_from_double(v, n), d): RC_NOMEM;
}

static int dectoint(fgw_dec_t *d, int *i)
{
    numeric n;

    pg_number(d, &n);
    return PGTYPESnumeric_to_int(&n, i)? RC_ERANG: 0;
}

static int dectodbl(fgw_dec_t *d, double *f)
{
    numeric n;

    pg_number(d, &n);
    return PGTYPESnumeric_to_double(&n, f)? RC_ERANG: 0;
}

static char *pg_decimal_string(fgw_dec_t *d, int scale)
{
    numeric n;

    pg_number(d, &n);
    return PGTYPESnumeric_to_asc(&n, scale);
}

static int dectoasc(fgw_dec_t *d, char *b, int len, int scale)
{
    char *s=pg_decimal_string(d, scale);
    size_t n;

    if (!s)
    {
	memset(b, ' ', len);
	return RC_ERANG;
    }
    n=strlen(s);
    if (scale<0 && strchr(s, '.'))
    {
	while (n && s[n-1]=='0')
	    n--;
	if (n && s[n-1]=='.')
	    n--;
    }
    memset(b, ' ', len);
    if (n<=(size_t) len)
	memcpy(b, s, n);
    PGTYPESchar_free(s);
    return n>(size_t) len? RC_ERANG: 0;
}

static int deccmp(fgw_dec_t *a, fgw_dec_t *b)
{
    numeric x, y;

    pg_number(a, &x);
    pg_number(b, &y);
    return PGTYPESnumeric_cmp(&x, &y);
}

static int pg_numop(fgw_dec_t *a, fgw_dec_t *b, fgw_dec_t *c,
		    int (*op)(numeric *, numeric *, numeric *))
{
    numeric x, y, *z=PGTYPESnumeric_new();
    int rc;

    if (!z)
	return RC_NOMEM;
    pg_number(a, &x);
    pg_number(b, &y);
    if (op==PGTYPESnumeric_div)
    {
	int weight=x.weight-y.weight;
	int scale=27-(weight>0? weight: 0);

	if (x.ndigits && y.ndigits && x.digits[0]<y.digits[0] && weight>0)
	    scale++;
	if (x.dscale<scale)
	    x.dscale=scale;
	if (y.dscale<scale)
	    y.dscale=scale;
    }
    rc=op(&x, &y, z);
    return pg_decimal_from(z, rc, c);
}

#define decadd(a,b,c) pg_numop(a, b, c, PGTYPESnumeric_add)
#define decsub(a,b,c) pg_numop(a, b, c, PGTYPESnumeric_sub)
#define decmul(a,b,c) pg_numop(a, b, c, PGTYPESnumeric_mul)
#define decdiv(a,b,c) pg_numop(a, b, c, PGTYPESnumeric_div)

static int rfmtdate(int d, char *picture, char *b)
{
    return PGTYPESdate_fmt_asc((date) d-SQSL_PG_EPOCH, picture, b)? RC_ERANG: 0;
}

static int rdefmtdate(int *d, char *picture, char *s)
{
    date result;

    if (PGTYPESdate_defmt_asc(&result, picture, s))
	return RC_ERANG;
    *d=result+SQSL_PG_EPOCH;
    return 0;
}

static const char *pg_date_picture(char *picture)
{
    const char *setting=getenv("DBDATE");
    char separator;
    int i, j=0;

    if (!setting || strlen(setting)!=5)
	return "mm/dd/yyyy";
    separator=setting[4];
    for (i=0; i<4; i++)
    {
	switch (setting[i])
	{
	  case 'D':
	  case 'M':
	    if (i && separator!='0')
		picture[j++]=separator;
	    picture[j++]=setting[i]=='D'? 'd': 'm';
	    picture[j++]=setting[i]=='D'? 'd': 'm';
	    break;
	  case 'Y':
	    if ((setting[i+1]!='2' && setting[i+1]!='4'))
		return "mm/dd/yyyy";
	    if (i && separator!='0')
		picture[j++]=separator;
	    memset(picture+j, 'y', setting[i+1]-'0');
	    j+=setting[++i]-'0';
	    break;
	  default:
	    return "mm/dd/yyyy";
	}
    }
    picture[j]='\0';
    return picture;
}

static int rdatestr(int d, char *b)
{
    char picture[16];

    return rfmtdate(d, (char *) pg_date_picture(picture), b);
}

static int rstrdate(char *s, int *d)
{
    char picture[16];

    return rdefmtdate(d, (char *) pg_date_picture(picture), s);
}

static int rjulmdy(int d, short *mdy)
{
    int values[3];
    int i;

    PGTYPESdate_julmdy((date) d-SQSL_PG_EPOCH, values);
    for (i=0; i<3; i++)
	mdy[i]=values[i];
    return 0;
}

static int rmdyjul(short *mdy, int *d)
{
    date value;
    int values[3]={mdy[0], mdy[1], mdy[2]}, check[3];

    PGTYPESdate_mdyjul(values, &value);
    PGTYPESdate_julmdy(value, check);
    if (memcmp(values, check, sizeof(values)))
	return RC_ERANG;
    *d=value+SQSL_PG_EPOCH;
    return 0;
}

static int rdayofweek(int d)
{
    return PGTYPESdate_dayofweek((date) d-SQSL_PG_EPOCH);
}

static void rtoday(int *d)
{
    date today;

    PGTYPESdate_today(&today);
    *d=today+SQSL_PG_EPOCH;
}

/*
** Qualifiers count YEAR through SECOND in steps of two, followed by F1..F5.
** Keep those qualifiers alongside the pgtypes timestamp or interval value.
*/
static const int64_t pg_units[]={
    12, 1, SQSL_DAY_USEC, 3600*SQSL_USEC, 60*SQSL_USEC, SQSL_USEC, 1
};

static int pg_last_field(int qual)
{
    return TU_END(qual)>TU_SECOND? 6: TU_END(qual)/2;
}

static int pg_first_field(int qual)
{
    return TU_START(qual)>TU_SECOND? 6: TU_START(qual)/2;
}

static int pg_fraction_digits(int qual)
{
    return TU_END(qual)>TU_SECOND? TU_END(qual)-TU_SECOND: 0;
}

static int pg_fraction_unit(int digits)
{
    static const int units[]={1000000, 100000, 10000, 1000, 100, 10, 1};

    return units[digits];
}

static void pg_timestamp_fields(int64_t value, int64_t fields[7])
{
    date day=value/SQSL_DAY_USEC;
    int64_t time=value%SQSL_DAY_USEC;
    int mdy[3], i;

    if (time<0)
    {
	day--;
	time+=SQSL_DAY_USEC;
    }
    PGTYPESdate_julmdy(day, mdy);
    fields[0]=mdy[2];
    fields[1]=mdy[0];
    fields[2]=mdy[1];
    for (i=3; i<7; i++)
    {
	fields[i]=time/pg_units[i];
	time%=pg_units[i];
    }
}

static void pg_default_fields(int first, int64_t fields[7])
{
    int i;

    fields[0]=first? 2000: 0;
    fields[1]=fields[2]=1;
    for (i=3; i<7; i++)
	fields[i]=0;
}

static int pg_make_timestamp(int64_t fields[7], int64_t *value)
{
    date day;
    int i, mdy[3], check[3];
    static const int limits[]={9999, 12, 31, 23, 59, 59, 999999};

    for (i=0; i<7; i++)
	if (fields[i]<0 || fields[i]>limits[i] || (i<3 && !fields[i]))
	    return RC_ERANG;
    mdy[0]=fields[1];
    mdy[1]=fields[2];
    mdy[2]=fields[0];
    PGTYPESdate_mdyjul(mdy, &day);
    PGTYPESdate_julmdy(day, check);
    if (memcmp(mdy, check, sizeof(mdy)))
	return RC_ERANG;
    *value=day*SQSL_DAY_USEC+fields[3]*pg_units[3]+fields[4]*pg_units[4]+
	   fields[5]*pg_units[5]+fields[6];
    return 0;
}

static int pg_parse_fields(char *s, int qual, int64_t fields[7])
{
    static const char separators[]="-- ::.";
    int i, first=pg_first_field(qual), last=pg_last_field(qual);
    int digits;
    char *end;

    for (i=first; i<=last; i++)
    {
	if (i>first && *s++!=separators[i-1])
	    return RC_ERANG;
	if (*s<'0' || *s>'9')
	    return RC_ERANG;
	errno=0;
	fields[i]=strtoll(s, &end, 10);
	if (errno)
	    return RC_ERANG;
	if (i==6)
	{
	    digits=end-s;
	    if (digits>6)
		return RC_ERANG;
	    fields[i]*=pg_fraction_unit(digits);
	}
	s=end;
    }
    while (*s==' ')
	s++;
    return *s? RC_ERANG: 0;
}

static int pg_format_fields(int64_t fields[7], int qual, int negative,
			    char *b, int len, int leading)
{
    static const char separators[]="-- ::.";
    int first=pg_first_field(qual), last=pg_last_field(qual);
    int i, n, digits;
    char *p=b;

    if (len<2)
	return RC_ERANG;
    if (negative || leading)
    {
	*p++=negative? '-': ' ';
	len--;
    }
    for (i=first; i<=last; i++)
    {
	if (i>first)
	{
	    if (len<2)
		return RC_ERANG;
	    *p++=separators[i-1];
	    len--;
	}
	digits=i==0? 4: (i==6? pg_fraction_digits(qual): 2);
	n=snprintf(p, len, leading && i==first && i!=6? "%*lld": "%0*lld",
		   leading && i==first && i!=6? leading: digits,
		   (long long) (i==6? fields[i]/pg_fraction_unit(digits): fields[i]));
	if (n<0 || n>=len)
	    return RC_ERANG;
	p+=n;
	len-=n;
    }
    *p='\0';
    return 0;
}

static int dtcvasc(char *s, fgw_dtime_t *dt)
{
    int64_t fields[7];
    int rc;

    pg_default_fields(pg_first_field(dt->dt_qual), fields);
    rc=pg_parse_fields(s, dt->dt_qual, fields);
    return rc? rc: pg_make_timestamp(fields, &dt->dt_usec);
}

static int dtextend(fgw_dtime_t *in, fgw_dtime_t *out)
{
    int64_t orig[7], fields[7];
    int i, first=pg_first_field(out->dt_qual), last=pg_last_field(out->dt_qual);
    int start=pg_first_field(in->dt_qual), end=pg_last_field(in->dt_qual);
    int frac=pg_fraction_unit(pg_fraction_digits(out->dt_qual));

    pg_timestamp_fields(in->dt_usec, orig);
    pg_default_fields(first, fields);
    if (first<start)
    {
	timestamp now;
	int64_t current[7];

	PGTYPEStimestamp_current(&now);
	pg_timestamp_fields(now, current);
	for (i=first; i<start && i<=last; i++)
	    fields[i]=current[i];
    }
    for (i=first; i<=last; i++)
	if (i>=start && i<=end)
	    fields[i]=orig[i];
    fields[6]=fields[6]/frac*frac;
    return pg_make_timestamp(fields, &out->dt_usec);
}

static void dtcurrent(fgw_dtime_t *out)
{
    timestamp now;
    fgw_dtime_t value;

    PGTYPEStimestamp_current(&now);
    value.dt_usec=now;
    value.dt_qual=TU_DTENCODE(TU_YEAR, TU_F5);
    IGNORE dtextend(&value, out);
}

static int dttoasc(fgw_dtime_t *dt, char *b)
{
    int64_t fields[7];

    pg_timestamp_fields(dt->dt_usec, fields);
    return pg_format_fields(fields, dt->dt_qual, 0, b, STRINGCONVSIZE, 0);
}

static int pg_scale_interval(long double value, int64_t *result)
{
    if (!isfinite(value) || value>=0x1p63L || value<=-0x1p63L)
	return RC_ERANG;
    *result=value;
    return 0;
}

static int pg_interval_months(fgw_intrvl_t *in)
{
    return TU_END(in->in_qual)<TU_DAY;
}

static int invextend(fgw_intrvl_t *in, fgw_intrvl_t *out)
{
    int last=pg_last_field(out->in_qual), months=pg_interval_months(out);
    int64_t unit=last==6? pg_fraction_unit(pg_fraction_digits(out->in_qual)):
			  pg_units[last];

    if (months!=pg_interval_months(in))
	return RC_IDTIV;
    out->in_usec=months? 0: in->in_usec/unit*unit;
    out->in_month=months? in->in_month/unit*unit: in->in_month;
    return 0;
}

static int pg_store_interval(int64_t fields[7], int negative, fgw_intrvl_t *out)
{
    int i, rc, months=pg_interval_months(out);
    long double total=0;
    int64_t result;

    for (i=pg_first_field(out->in_qual); i<=pg_last_field(out->in_qual); i++)
	total+=(long double) fields[i]*pg_units[i];
    rc=pg_scale_interval(negative? -total: total, &result);
    if (rc)
	return rc;
    if (months && (result>LONG_MAX || result<LONG_MIN))
	return RC_ERANG;
    out->in_month=months? (long) result: 0;
    out->in_usec=months? 0: result;
    return invextend(out, out);
}

static int incvasc(char *s, fgw_intrvl_t *out)
{
    int64_t fields[7]={0};
    int negative=0, rc;
    interval *value;

    while (*s==' ')
	s++;
    negative=*s=='-';
    if (*s=='-' || *s=='+')
	s++;
    rc=pg_parse_fields(s, out->in_qual, fields);
    if (!rc)
	return pg_store_interval(fields, negative, out);

    value=PGTYPESinterval_from_asc(s, NULL);
    if (!value)
	return rc;
    if ((pg_interval_months(out) && value->time) ||
	(!pg_interval_months(out) && value->month) ||
	(negative && (value->time==INT64_MIN || value->month==LONG_MIN)))
	rc=RC_IDTIV;
    else
    {
	out->in_month=negative? -value->month: value->month;
	out->in_usec=negative? -value->time: value->time;
	rc=invextend(out, out);
    }
    PGTYPESinterval_free(value);
    return rc;
}

static int pg_interval_fields(fgw_intrvl_t *in, int64_t fields[7])
{
    int i, first=pg_first_field(in->in_qual);
    int64_t value=pg_interval_months(in)? in->in_month: in->in_usec;
    int negative=value<0;

    memset(fields, 0, sizeof(int64_t)*7);
    for (i=first; i<=pg_last_field(in->in_qual); i++)
    {
	fields[i]=value/pg_units[i];
	if (negative)
	    fields[i]=-fields[i];
	value%=pg_units[i];
    }
    return negative;
}

static int intoasc(fgw_intrvl_t *in, char *b)
{
    int64_t fields[7];
    int negative=pg_interval_fields(in, fields);

    if (in->in_month && in->in_usec)
    {
	interval value={in->in_usec, in->in_month};
	char *s=PGTYPESinterval_to_asc(&value);

	if (!s)
	    return RC_ERANG;
	snprintf(b, STRINGCONVSIZE, "%s", s);
	PGTYPESchar_free(s);
	return 0;
    }
    return pg_format_fields(fields, in->in_qual, negative, b, STRINGCONVSIZE,
			   TU_FLEN(in->in_qual));
}

static int pg_datetime_shift(fgw_dtime_t *dt, fgw_intrvl_t *in,
			     fgw_dtime_t *out, int subtract)
{
    timestamp current=dt->dt_usec, answer;
    interval delta={in->in_usec, in->in_month};
    int rc;

    if (subtract && (delta.time==INT64_MIN || delta.month==LONG_MIN))
	return RC_ERANG;
    rc=subtract? PGTYPEStimestamp_sub_interval(&current, &delta, &answer):
		 PGTYPEStimestamp_add_interval(&current, &delta, &answer);
    if (rc)
	return RC_ERANG;
    out->dt_qual=dt->dt_qual;
    out->dt_usec=answer;
    return dtextend(out, out);
}

#define dtaddinv(dt,in,out) pg_datetime_shift(dt, in, out, 0)
#define dtsubinv(dt,in,out) pg_datetime_shift(dt, in, out, 1)

static int dtsub(fgw_dtime_t *a, fgw_dtime_t *b, fgw_intrvl_t *out)
{
    int64_t fields1[7], fields2[7];
    int rc=0;

    out->in_month=0;
    out->in_usec=0;
    if (pg_interval_months(out))
    {
	pg_timestamp_fields(a->dt_usec, fields1);
	pg_timestamp_fields(b->dt_usec, fields2);
	out->in_month=(fields1[0]-fields2[0])*12+fields1[1]-fields2[1];
    }
    else
	rc=pg_scale_interval((long double) a->dt_usec-b->dt_usec, &out->in_usec);
    return rc? rc: invextend(out, out);
}

static int invmuldbl(fgw_intrvl_t *in, double f, fgw_intrvl_t *out)
{
    int64_t month, usec;
    int rc=pg_scale_interval((long double) in->in_month*f, &month);

    if (rc || month<LONG_MIN || month>LONG_MAX)
	return RC_ERANG;
    if ((rc=pg_scale_interval((long double) in->in_usec*f, &usec)))
	return rc;
    out->in_qual=in->in_qual;
    out->in_month=month;
    out->in_usec=usec;
    return invextend(out, out);
}

static int invdivdbl(fgw_intrvl_t *in, double f, fgw_intrvl_t *out)
{
    return f==0? RC_DZERO: invmuldbl(in, 1.0/f, out);
}

static int invdivinv(fgw_intrvl_t *a, fgw_intrvl_t *b, double *out)
{
    int months=pg_interval_months(a);
    double numerator, denominator;

    if (months!=pg_interval_months(b))
	return RC_IDTIV;
    numerator=months? a->in_month: a->in_usec;
    denominator=months? b->in_month: b->in_usec;
    if (!denominator)
	return RC_DZERO;
    *out=numerator/denominator;
    return 0;
}

static void rsetnull(int type, char *p)
{
    if (type==CDTIMETYPE)
	((fgw_dtime_t *) p)->dt_usec=0;
    else
    {
	((fgw_intrvl_t *) p)->in_usec=0;
	((fgw_intrvl_t *) p)->in_month=0;
    }
}

/*
** Render and read SQSL datetime pictures. pgtypes uses a different
** spelling for fractions and has no interval picture interface.
*/
static const char *const pg_month_names[]={
    "January", "February", "March", "April", "May", "June",
    "July", "August", "September", "October", "November", "December"
};

static int pg_picture_field(char c)
{
    switch (c)
    {
      case 'y':
      case 'Y': return 0;
      case 'm':
      case 'b':
      case 'B': return 1;
      case 'd': return 2;
      case 'H':
      case 'I': return 3;
      case 'M': return 4;
      case 'S': return 5;
      case 'F': return 6;
      default: return -1;
    }
}

static int pg_picture_width(char **picture, char code)
{
    if (code=='F' && **picture>='1' && **picture<='6')
	return *(*picture)++-'0';
    return code=='Y'? 4: (code=='F'? 5: 2);
}

static int pg_read_picture(char *s, char *picture, int64_t fields[7])
{
    int field, width, i, j, pm=-1, short_year=0;
    char code;

    for (; *picture; picture++)
    {
	if (*picture!='%' || picture[1]=='%')
	{
	    if (*s!=*picture)
		return RC_ERANG;
	    s++;
	    if (*picture=='%')
		picture++;
	    continue;
	}
	code=*++picture;
	if (!code)
	    return RC_ERANG;
	if (code=='p')
	{
	    if (*s && (s[0]=='p' || s[0]=='P'))
		pm=1;
	    else if (*s && (s[0]=='a' || s[0]=='A'))
		pm=0;
	    if (pm<0 || (s[1]!='m' && s[1]!='M'))
		return RC_ERANG;
	    s+=2;
	    continue;
	}
	field=pg_picture_field(code);
	if (field<0)
	    return RC_ERANG;
	if (code=='b' || code=='B')
	{
	    for (i=0; i<12; i++)
	    {
		width=code=='b'? 3: strlen(pg_month_names[i]);
		for (j=0; j<width && s[j] &&
		     fgw_tolower(s[j])==fgw_tolower(pg_month_names[i][j]); j++);
		if (j==width)
		    break;
	    }
	    if (i==12)
		return RC_ERANG;
	    fields[1]=i+1;
	    s+=width;
	    continue;
	}
	picture++;
	width=pg_picture_width(&picture, code);
	picture--;
	fields[field]=0;
	for (i=0; i<width && *s>='0' && *s<='9'; i++)
	    fields[field]=fields[field]*10+*s++-'0';
	if (!i)
	    return RC_ERANG;
	if (code=='F')
	    fields[6]*=pg_fraction_unit(i);
	short_year|=code=='y';
    }
    if (pm>=0)
	fields[3]=fields[3]%12+(pm? 12: 0);
    if (short_year)
	fields[0]+=(fields[0]<70)? 2000: 1900;
    while (*s==' ')
	s++;
    return *s? RC_ERANG: 0;
}

static int pg_write_picture(int64_t fields[7], char *p, char *b, int len,
			    int negative)
{
    char code;
    int field, width, count;
    int64_t value;

    if (len<1)
	return RC_ERANG;
    if (negative && len>1)
    {
	*b++='-';
	len--;
    }
    while (*p && len>1)
    {
	if (*p!='%' || p[1]=='%')
	{
	    *b++=*p++;
	    len--;
	    if (p[-1]=='%')
		p++;
	    continue;
	}
	p++;
	code=*p++;
	if (!code)
	    return RC_ERANG;
	field=pg_picture_field(code);
	if (code=='p')
	    count=snprintf(b, len, "%s", fields[3]<12? "AM": "PM");
	else if (field<0)
	    return RC_ERANG;
	else if (code=='b' || code=='B')
	{
	    if (fields[1]<1 || fields[1]>12)
		return RC_ERANG;
	    count=snprintf(b, len, "%.*s", code=='b'? 3: 32,
			   pg_month_names[fields[1]-1]);
	}
	else
	{
	    value=fields[field];
	    width=pg_picture_width(&p, code);
	    if (code=='y')
		value%=100;
	    else if (code=='I')
		value=value%12? value%12: 12;
	    else if (code=='F')
		value/=pg_fraction_unit(width);
	    count=snprintf(b, len, "%0*lld", width, (long long) value);
	}
	if (count<0 || count>=len)
	    return RC_ERANG;
	b+=count;
	len-=count;
    }
    *b='\0';
    return *p? RC_ERANG: 0;
}

static int dtcvfmtasc(char *s, char *picture, fgw_dtime_t *out)
{
    int64_t fields[7];
    int rc;

    if (!picture)
	return dtcvasc(s, out);
    pg_default_fields(pg_first_field(out->dt_qual), fields);
    rc=pg_read_picture(s, picture, fields);
    return rc? rc: pg_make_timestamp(fields, &out->dt_usec);
}

static int incvfmtasc(char *s, char *picture, fgw_intrvl_t *out)
{
    int64_t fields[7]={0};
    int rc, negative=*s=='-';

    if (!picture)
	return incvasc(s, out);
    if (*s=='-' || *s=='+')
	s++;
    rc=pg_read_picture(s, picture, fields);
    return rc? rc: pg_store_interval(fields, negative, out);
}

static int dttofmtasc(fgw_dtime_t *value, char *b, int len, char *picture)
{
    int64_t fields[7];

    pg_timestamp_fields(value->dt_usec, fields);
    return pg_write_picture(fields, picture, b, len, 0);
}

static int intofmtasc(fgw_intrvl_t *value, char *b, int len, char *picture)
{
    int64_t fields[7];
    int negative=pg_interval_fields(value, fields);

    return pg_write_picture(fields, picture, b, len, negative);
}

static int pg_numeric_picture(fgw_dec_t *value, char *picture, char *b, int len)
{
    char *s, *digits, *dot, *decimal_point=strchr(picture, '.');
    int i, j, n, frac=0, integer, negative, fill=' ', left=-1, sign=-1;
    int out_len=strlen(picture);

    if (out_len>=len)
	return RC_ERANG;
    for (i=decimal_point? decimal_point-picture+1: out_len; i<out_len; i++)
	if (strchr("#&*<", picture[i]))
	    frac++;
    s=pg_decimal_string(value, frac);
    if (!s)
	return RC_ERANG;
    negative=*s=='-';
    digits=s+negative;
    dot=strchr(digits, '.');
    integer=dot? dot-digits: strlen(digits);
    if (integer==1 && *digits=='0')
	integer=0;
    j=0;
    for (i=0; i<out_len; i++)
    {
	b[i]=picture[i];
	if (decimal_point && picture+i>decimal_point && strchr("#&*<", picture[i]))
	    b[i]=dot && (size_t) j<strlen(dot+1)? dot[++j]: '0';
	if (picture[i]=='&' || picture[i]=='*')
	    fill=picture[i]=='&'? '0': '*';
    }
    j=integer;
    for (i=decimal_point? decimal_point-picture-1: out_len-1; i>=0; i--)
	switch (picture[i])
	{
	  case '#':
	  case '&':
	  case '*':
	  case '<':
	    b[i]=j? digits[--j]: fill;
	    if (picture[i]=='<')
		left=i;
	    break;
	  case ',':
	    b[i]=j? ',': fill;
	    break;
	  case '-':
	  case '+':
	  case '(':
	  case '$':
	    if (i>0 && picture[i-1]==picture[i] && j)
		b[i]=digits[--j];
	    else if (sign<0 || picture[i]!=picture[sign])
	    {
		sign=i;
		b[i]=(picture[i]=='$' || (negative && picture[i]!='+') ||
		      (!negative && picture[i]=='+'))? picture[i]: ' ';
	    }
	    else
		b[i]=' ';
	    break;
	}
    if (!negative)
	for (i=0; i<out_len; i++)
	    if (picture[i]==')')
		b[i]=' ';
    if (j)
	for (i=0; i<out_len; i++)
	    if (strchr("#&*<>", picture[i]))
		b[i]='*';
    if (left>=0)
    {
	n=left;
	while (n<out_len && b[n]==' ')
	    n++;
	if (n>left)
	{
	    memmove(b+left, b+n, out_len-n);
	    out_len-=n-left;
	}
    }
    b[out_len]='\0';
    PGTYPESchar_free(s);
    return 0;
}

static int pg_add_intervals(fgw_intrvl_t *a, fgw_intrvl_t *b,
			    fgw_intrvl_t *out, int subtract)
{
    int64_t m;
    int sign=subtract? -1: 1;
    int rc;

    if (pg_interval_months(a)!=pg_interval_months(b))
	return RC_IDTIV;
    rc=pg_scale_interval((long double) a->in_month+sign*(long double) b->in_month, &m);
    if (rc || m<LONG_MIN || m>LONG_MAX)
	return RC_ERANG;
    rc=pg_scale_interval((long double) a->in_usec+sign*(long double) b->in_usec,
			  &out->in_usec);
    if (rc)
	return rc;
    out->in_month=m;
    return invextend(out, out);
}
#endif /* !USE_INFORMIX */

static int rxu_qualifier(int q1,int q2, int i);

extern TGLOB parserstate_t *pstate;

/*
** errorinfo area (for external functions)
*/
char *rxu_errorinfo()
{
    return pstate->errorinfo->extra;
}

/*
** true if script interrupted by user
*/
int rxu_interrupted()
{
    return (int_flag!=0);
}

/*
** API generated errors
*/
void rxu_getmessage(int e, char *b, int l)
{
#ifdef USE_INFORMIX
    char m[256];
    int len;

    rgetlmsg(e, (char *) &m, (l<sizeof(m))? l: sizeof(m)-1, &len);
    sprintf(b, "%i ", e);
    strncat(b, m, l-strlen(b));
#else
    if (l>0)
	snprintf(b, l, "%d %s", e, e>0? strerror(e): "Unknown runtime error");
#endif
}

/*
** add fd
*/
int rxu_addfd(int fd, ssize_t (*r)(), ssize_t (*w)(), int (*c)())
{
    int fd_id;
    fgw_fdesc *fd_p;

    fd_id=fgw_addfd(fd, r, w, c);
    if (fd_id>=0)
    {
	fd_p=fgw_findfd(fd_id, 0);
	fd_p->fd_entry.signature=pstate->signature|SS_INTERNAL;
    }
    return fd_id;
}

/*
** true if stream fd has unread bytes buffered inside fgw_fdread
*/
int rxu_fdready(int fd_id)
{
    int save_errno=errno;
    fgw_fdesc *fd_p;
    int ready=0;

    if ((fd_p=fgw_findfd(fd_id, pstate->signature|SS_INTERNAL)) &&
	fd_p->fd_buflen>0)
	ready=1;
    errno=save_errno;
    return ready;
}
/*
** Nulls 
**
** FIXME tests for null stack element
*/
int rxu_isnull(exprstack_t *r)
{
    return (r->length<0);
}
 
/*
** assigns null int value to stack entry
*/
void rxu_setnull(exprstack_t *r, int t)
{
    r->type=t;
    r->length=-1;
}

/*
** Conversion to base types
**
** converts stack entries to booleans
*/
int rxu_toboolean(exprstack_t *r, int *n)
{
    int i, isnull;

    isnull=rxu_isnull(r);
    if (n)
	*n=isnull;
    switch (r->type)
    {
      case CINTTYPE:
      case CDATETYPE:
	return (r->val.intvalue!=0);
      case CDOUBLETYPE:
	return (r->val.real!=0);
      case CDECIMALTYPE:
      case CMONEYTYPE:
	if (isnull)
	    return 0;
	status=dectoint(r->val.decimal, &i);
	return (i!=0);
      case CDTIMETYPE:
	return 1;
      case CINVTYPE:
	if (isnull)
	    return 0;
#ifdef USE_INFORMIX
	status=dectoint(&(r->val.interval->in_dec), &i);
	return (i!=0);
#else
	return r->val.interval->in_month || r->val.interval->in_usec;
#endif
      case CSTRINGTYPE:
	return (strlen(r->val.string)>1 || *r->val.string!='0');
      default:
	if (n)
	    *n=1;
	return 0;
    }
}

/*
** converts stack entries to integers
*/
int rxu_toint(r, n)
exprstack_t *r;
int *n;
{
    int i;
    char *e;

    if (n)
	*n=rxu_isnull(r);

    /* we use a predictable value if we can't convert, input is null */
    i=-1;
    switch (r->type)
    {
      case CINTTYPE:
      case CDATETYPE:
      case FGWIDTYPE:
	return r->val.intvalue;
      case CDOUBLETYPE:
	i=r->val.real;
	break;
      case CDECIMALTYPE:
      case CMONEYTYPE:
	if (status=dectoint(r->val.decimal, &i))
	    goto cantconvert;
	break;
      case CSTRINGTYPE:
/*
** we could have a float so try it first
*/
	i=strtod(r->val.string, &e);
	if (e!=r->val.string)
	{
	    if (!*e)
		break;
/*
** didn't go thru, could it be an int?
*/
	    i=strtol(r->val.string, &e, 0);
	    if (!*e)
		break;
	}
      default:
cantconvert:
	if (n)
	    *n=1;
    }
    return i;
}

/*
** converts stack entries to floats
*/
double rxu_todouble(exprstack_t *r, int *n)
{
    double f;
    char *e;

    if (n)
	*n=rxu_isnull(r);

    /* we use a predictable value if we can't convert, input is null */
    f=-1;
    switch (r->type)
    {
      case CINTTYPE:
      case CDATETYPE:
	f=r->val.intvalue;
	break;
      case CDOUBLETYPE:
	return r->val.real;
      case CDECIMALTYPE:
      case CMONEYTYPE:
	if (status=dectodbl(r->val.decimal, &f))
	    goto cantconvert;
	break;
      case CSTRINGTYPE:
	f=strtod(r->val.string, &e);
	if (e!=r->val.string && !*e)
	     break;
      default:
cantconvert:
	if (n)
	    *n=1;
    }
    return f;
}

/*
** converts stack entries to decimals
*/
fgw_dec_t *rxu_todecimal(exprstack_t *r, fgw_dec_t *b, int *n)
{
    int isnull;

    isnull=rxu_isnull(r);
    if (n)
	*n=isnull;
    switch (r->type)
    {
      case CDECIMALTYPE:
      case CMONEYTYPE:
	return r->val.decimal;
      case CSTRINGTYPE:
	status=deccvasc(r->val.string, strlen(r->val.string), b);
	break;
      case CDATETYPE:
      case CINTTYPE:
	status=deccvint(r->val.intvalue, b);
	break;
      case CDOUBLETYPE:
	status=deccvdbl(r->val.real, b);
	break;
      default:
	if (n)
	    *n=1;
    }

    /* return a predictable value on null or error */
    if (status || isnull)
	status=deccvint(-1, b);
    return b;
}

#ifdef NT
/*
** Newer MinGW builds use -D__USE_MINGW_ANSI_STDIO=1 (also needed for %lld),
** which produces 2-digit exponents. Older MinGW / MSVCRT (e.g. gcc 3.4.4)
** ignores it and formats exponents with 3 digits (e+000); collapse a leading 0
** so both paths stay consistent.
*/
static void rxu_fixexp(char *b)
{
    char *p=b;

    while (*p)
    {
	if ((*p=='e' || *p=='E') && (p[1]=='+' || p[1]=='-') &&
	    p[2]=='0' && p[3]>='0' && p[3]<='9' &&
	    p[4]>='0' && p[4]<='9' && !(p[5]>='0' && p[5]<='9'))
	    memmove(p+2, p+3, strlen(p+3)+1);
	p++;
    }
}
#endif

/*
** converts stack entries to strings
*/
char *rxu_tostring(exprstack_t *r, char *b, int *n)
{
    int isnull;
    char *p;

    isnull=rxu_isnull(r);
    if (n)
	*n=isnull;
    if (isnull)
    {
	*b='\0';
    }
    else switch (r->type)
    {
      case CSTRINGTYPE:
	return r->val.string;
      case CDTIMETYPE:
	status=dttoasc(r->val.datetime, b);
	break;
      case CINVTYPE:
	status=intoasc(r->val.interval, b);
	break;
      case CDATETYPE:
	rdatestr(r->val.intvalue, b);
	break;
      case CINTTYPE:
	sprintf(b, "%i", r->val.intvalue);
	break;
      case CDOUBLETYPE:
	sprintf(b, "%.6g", r->val.real);
#ifdef NT
	rxu_fixexp(b);
#endif
	break;
      case CDECIMALTYPE:
      case CMONEYTYPE:
/* FIXME: I should probably handle DBMONEY here */
	status=dectoasc(r->val.decimal, b, STRINGCONVSIZE-1, -1);
	p=b+STRINGCONVSIZE-2;
	while (*p==' ')
	    p--;
	*++p='\0';
	break;
      case FGWBYTETYPE:
	return "";
      default:
	if (n)
	    *n=1;
	*b='\0';
    }
    return b;
}

/*
** converts stack entries to bytes
*/
char *rxu_tobyte(exprstack_t *r, char *b, int *l, int *n)
{
    int isnull;
    char *p;

    isnull=rxu_isnull(r);
    if (n)
	*n=isnull;
    switch (r->type)
    {
      case FGWBYTETYPE:
	if (l)
	    *l=r->length;
	return r->val.string;
      case CSTRINGTYPE:
	if (l)
	    *l=strlen(r->val.string);
	return r->val.string;
      default:
	if (n)
	    *n=1;
	if (l)
	    *l=0;
	return "";
    }
    return b;
}
/*
** converts stack entries to dates
*/
int rxu_todate(exprstack_t *r, int *n)
{
    char *e;
    int d, isnull;
    char str[STRINGCONVSIZE];
    fgw_dtime_t dt1;

    isnull=rxu_isnull(r);
    if (n)
	*n=isnull;
    if (isnull)
	return 0;

    switch (r->type)
    {
      case CINTTYPE:
      case CDATETYPE:
	d=r->val.intvalue;
	break;
      case CDTIMETYPE:
#ifdef I4GLVER
	pushdtime(r->val.datetime);
	popdate(&d);		/* FIXME in some 4gl versions popdate
				   takes an int4 *, which in turn in some 4gl
				   versions is a long and not an int */
#else
	dt1.dt_qual=TU_DTENCODE(TU_YEAR, TU_DAY);
	IGNORE dtextend(r->val.datetime, &dt1);
	IGNORE dttoasc(&dt1, (char *) &str);
	IGNORE rdefmtdate(&d, "yyyy-mm-dd", str);
#endif
	break;
      case CDOUBLETYPE:
	d=r->val.real;
	break;
      case CDECIMALTYPE:
      case CMONEYTYPE:
	status=dectoint(r->val.decimal, &d);
	break;
      case CSTRINGTYPE:
	rstrdate(r->val.string, &d);
	break;
      default:
	if (n)
	    *n=1;
	d=0;
    }
    return d;
}

/*
** converts 3 date parts into a date
*/
int rxu_mdy2date(short *d, int *n)
{
     return rmdyjul(d, n);
}

/*
** converts stack entries to datetimes
*/
fgw_dtime_t *rxu_todtime(exprstack_t *r, fgw_dtime_t *dt, int q, int *n)
{
    char str[STRINGCONVSIZE];
    fgw_dtime_t dt1;

    if (n)
	*n=rxu_isnull(r);
    dt->dt_qual=q;
    switch (r->type)
    {
      case CDTIMETYPE:
	if (q<0)
	    return r->val.datetime;
	status=dtextend(r->val.datetime, dt);
	return dt;
      case CDATETYPE:
	if (q<0)
	    dt->dt_qual=TU_DTENCODE(TU_YEAR, TU_DAY);
#ifdef I4GLVER
	pushdate(r->val.intvalue);
	popdtime(dt, dt->dt_qual);
#else
	IGNORE rfmtdate(r->val.intvalue, "yyyy-mm-dd", (char *) &str);
	dt1.dt_qual=TU_DTENCODE(TU_YEAR, TU_DAY);
	if (q<0)
	    IGNORE dtcvasc(str, dt);
	else
	{
	    IGNORE dtcvasc(str, &dt1);
	    IGNORE dtextend(&dt1, dt);
	}
#endif
	return dt;
      case CSTRINGTYPE:
	if (q<0)
	     dt->dt_qual=TU_DTENCODE(TU_YEAR, TU_SECOND);
	status=dtcvasc(r->val.string, dt);
	return dt;
      default:
	if (n)
	    *n=1;
	rsetnull(CDTIMETYPE, (char *) dt); /* FIXME */
	return dt;
    }
}

/*
** converts stack entries to intervals
*/
fgw_intrvl_t *rxu_toinv(exprstack_t *r, fgw_intrvl_t *in, int q, int *n)
{
    char cbuf[STRINGCONVSIZE], *s;
 
    if (n)
	*n=rxu_isnull(r);
    in->in_qual=q;
    switch (r->type)
    {
      case CINVTYPE:
	if (q<0)
	    return r->val.interval;
	status=invextend(r->val.interval, in);
	return in;
      case CSTRINGTYPE:
	if (q<0)
	    in->in_qual=TU_IENCODE(5, TU_DAY, TU_F5);
	status=incvasc(r->val.string, in);
	return in;
      default:
	if (q>0)
	    switch (r->type)
	    {
	      case CINTTYPE:
	      case CDECIMALTYPE:
	      case CMONEYTYPE:
	      case CDOUBLETYPE:
		s=rxu_tostring(r, (char *) &cbuf, NULL);
		status=incvasc(s, in);
		return in;
	    }
	if (n)
	    *n=1;
	rsetnull(CINVTYPE, (char *) in); /* FIXME */
	return in;
    }
}

/*
** converts stack entries to pictorial strings
*/
char *rxu_topictstring(exprstack_t *r, char *b, int l, char *p, int t, int n)
{

#ifndef USE_INFORMIX
    fgw_dec_t number;
#endif

    /* FIXME: conversion / preserve length not implemented */
    if (rxu_isnull(r))
    {
	*b='\0';
	return b;
    }
    switch (r->type)
    {
      case CDECIMALTYPE:
      case CMONEYTYPE:
#ifdef USE_INFORMIX
	status=rfmtdec(r->val.decimal, p, b);
#else
	status=pg_numeric_picture(r->val.decimal, p, b, l);
#endif
	break;
      case CDOUBLETYPE:
#ifdef USE_INFORMIX
	status=rfmtdouble(r->val.real, p, b);
#else
	if (!(status=deccvdbl(r->val.real, &number)))
	    status=pg_numeric_picture(&number, p, b, l);
#endif
	break;
      case CDATETYPE:
	status=rfmtdate(r->val.intvalue, p, b);
	break;
#if defined(HAS_DTFMT) || !defined(USE_INFORMIX)
      case CDTIMETYPE:
	status=dttofmtasc(r->val.datetime, b, l, p);
	break;
      case CINVTYPE:
	status=intofmtasc(r->val.interval, b, l, p);
	break;
#endif
      case CINTTYPE:
#ifdef USE_INFORMIX
	status=rfmtlong(r->val.intvalue, p, b);
#else
	if (!(status=deccvint(r->val.intvalue, &number)))
	    status=pg_numeric_picture(&number, p, b, l);
#endif
	break;
      default:
	strncpy(b, p, l-1);
	b[l]='\0';
    }
    return b;
}

/*
** converts stack entries to sprintf strings
*/
char *rxu_tofmtstring(exprstack_t *r, char *b, int l, char *p, int t, int n)
{
    exprstack_t *e, cnv;
    *b='\0';

    /* FIXME: conversion / preserve space not implemented */
    if (rxu_isnull(r))
	return b;

    e=r;
    if (t && e->type != t)
    {
	e=&cnv;
	memset(e, 0, sizeof(cnv));
	e->type=t;
	switch(t)
        {
	  case CINTTYPE:
	    cnv.val.intvalue=rxu_toint(r, NULL);
	    break;
	  case CDOUBLETYPE:
	    cnv.val.real=rxu_todouble(r, NULL);
	    break;
	  default:
	    status=RC_NIMPL;
	    return b;
	}
    }
    switch (e->type)
    {
      case CDECIMALTYPE:
      case CMONEYTYPE:

      case CDOUBLETYPE:
	sprintf(b, p, e->val.real);
#ifdef NT
	rxu_fixexp(b);
#endif
	break;
      case CDATETYPE:
#if defined(HAS_DTFMT) || !defined(USE_INFORMIX)
      case CDTIMETYPE:
      case CINVTYPE:
#endif
	status=RC_NIMPL;
      case CINTTYPE:
	sprintf(b, p, e->val.intvalue);
	break;
      default:
	status=RC_NIMPL;
    }
    return b;
}

/*
** expression character width
*/
int rxu_exprwidth(exprstack_t *e)
{
    int l=0;

    switch(e->type)
    {
      case CMONEYTYPE:
	l++;
	/* FALLTHROUGH */
      case CDECIMALTYPE:
	l+=PRECTOT(e->length);
	if (PRECDEC(e->length))
	   l++;
	break;
      default:
	l=e->length;
    }
    return l;
}

/*
** Conversion from strings
**
** Where buffers are required, they need to be preallocated
** converts a string into a decimal exprstack_t
*/
int rxu_cvdecimal(exprstack_t *r, char *s)
{
    return deccvasc(s, strlen(s), r->val.decimal);
}

/*
** converts a string into a datetime exprstack_t
*/
int rxu_cvfmtdtime(exprstack_t *r, char *s, char *p)
{
    return p? dtcvfmtasc(s, p, r->val.datetime): dtcvasc(s, r->val.datetime);
}

/*
** converts a string into an interval exprstack_t
*/
int rxu_cvfmtinv(exprstack_t *r, char *s, char *p)
{
    return p? incvfmtasc(s, p, r->val.interval): incvasc(s, r->val.interval);
}

/*
** converts a string into a date exprstack_t
*/
int rxu_cvfmtdate(exprstack_t *r, char *s, char *p)
{
    return rdefmtdate(&r->val.intvalue, p, s);
}

/*
** Conversion from base types
**
** assigns int value to stack entry
*/
void rxu_setint(exprstack_t *r, int v, int n)
{
    
    r->type=CINTTYPE;
    if (n)
	rxu_setnull(r, CINTTYPE);
    else
    {
	r->val.intvalue=v;
	r->length=0;
    }
}

/*
** assigns double value to stack entry
*/
void rxu_setdouble(exprstack_t *r, double v, int n)
{
    
    r->type=CDOUBLETYPE;
    if (n)
	rxu_setnull(r, CDOUBLETYPE);
    else
    {
	r->val.real=v;
	r->length=0;
    }
}

/*
** function API
**
** returns first element in list, element count
*/
exprstack_t *rxu_arglist(fgw_stacktype *s, int *c)
{
    exprstack_t *i;

    if (i=(exprstack_t *) fgw_stackpeek(s))
    {
	if (c)
	    *c=i->count;
	if (i->type==-1)
	    return NULL;
	else
	    return i-i->count+1;
    }
/*
** there should always be an empty arg list marker, but you never know
*/
    else
    {
	if (c)
	     *c=0;
	return NULL;
    }
}

/*
** returns first element in list, element count
*/
exprstack_t *rxu_arglist2(fgw_stacktype *s, int *c)
{
    exprstack_t *i;
    int a;

    if (i=(exprstack_t *) fgw_stackpeek(s))
    {

	/* skip element list */
	if (i->type=-1)
	    a=1;
	else
	    a=i->count;

	/* deal with argument list */
	i=i-a;
	if (c)
	    *c=i->count;
	if (i->type==-1)
	    return NULL;
	else
	    return i-i->count+1;
    }
/*
** there should always be an empty arg list marker, but you never know
*/
    else
    {
	if (c)
	     *c=0;
	return NULL;
    }
}

/*
** drops args list
*/
void rxu_noresult(fgw_stacktype *s)
{
    exprstack_t *i;
    int c, c1;

    i=(exprstack_t *) fgw_stackpeek(s);
    if ((c=i->count) && (i->type!=EMPTYMARKER))
	for (c1=c; c1; c1--, i--)
	    rxu_freetssstack(i);
    if (c>1)
	fgw_stackdrop(s, c-1);
    i=(exprstack_t *) fgw_stackpeek(s);
    i->type=EMPTYMARKER;
    i->count=0;
}

/*
** drops args list, pushes return value (can be called repeatedly)
*/
void rxu_pushresult(fgw_stacktype *s, exprstack_t *o)
{
    exprstack_t *t;
    int c, c1;
 
    t=(exprstack_t *) fgw_stackpeek(s);
    o->count=1;
    o->flags|=EF_RETSTACK;
    if (t->type==EMPTYMARKER)
	fgw_stackdrop(s, 1);
    else if ((c=t->count) && !(t->flags & EF_RETSTACK))
    {
	for (c1=c; c1; c1--, t--)
	    rxu_freetssstack(t);
	fgw_stackdrop(s, c);
    }
    else
	o->count=c+1;
    fgw_stackpush(s, o);
}

/*
** drops args list, pushes return value (can be called repeatedly)
** element + arg list case
*/
void rxu_pushresult2(fgw_stacktype *s, exprstack_t *i, exprstack_t *o)
{
    exprstack_t *t;
    int c, c1;
 
    t=(exprstack_t *) fgw_stackpeek(s);
    o->count=1;
    o->flags|=EF_RETSTACK;
    if (!(t->flags & EF_RETSTACK))
    {

	/* drop element list - tss space freed on individual calls */
	if (t->type==EMPTYMARKER)
	    fgw_stackdrop(s, 1);
	else if ((c=t->count))
	    fgw_stackdrop(s, c);

	/* drop argument list - tss freed now */
	t=(exprstack_t *) fgw_stackpeek(s);
	if (t->type==EMPTYMARKER)
	    fgw_stackdrop(s, 1);
	else if ((c=t->count))
	{
	    for (c1=c; c1; c1--, t--)
		rxu_freetssstack(t);
	    fgw_stackdrop(s, c);
	}
    }
    else
	o->count=t->count+1;
    rxu_freetssstack(i);
    fgw_stackpush(s, o);
}

/*
** expression stack TSS memory allocation
*/
char *rxu_malloc(int s)
{
    return fgw_tssmalloc(&pstate->exphead, s);
}

/*
** expression stack TSS memory reallocation
*/
char *rxu_realloc(char *p, int s)
{
    return fgw_tssrealloc(&pstate->exphead, p, s);
}

/*
** free TSS allocated memory if necessary
*/
void rxu_freetssstack(exprstack_t *e)
{
    switch(e->type)
    {
      case CSTRINGTYPE:
      case CINVTYPE:
      case CDTIMETYPE:
      case CDECIMALTYPE:
      case CMONEYTYPE:
        if (e->val.string && !(e->flags & EF_NOTONTSS))
	{
            fgw_tssfree(&pstate->exphead, e->val.string);
	    e->val.string=NULL;
	}
    }
}

/*
** Multi value returns stack handling
**
** When a function returns multiple values, and an argument on the stack is used 
** repeatedly across return value pushes, TSS on the stack can't be freed by the
** push itself, as it would lead to corruption / crashes etc.
** This pair of functions handles the TSS correctly: save the affected TSS at
** function entry, free it after all the pushes.
** This does not need to be done for those stack entries only used before the
** first result push.
**
** TSS save
*/
char *rxu_tsssave(e)
exprstack_t *e;
{
    switch (e->type)
    {
      case CSTRINGTYPE:
      case FGWBYTETYPE:
      case CDECIMALTYPE:
      case CMONEYTYPE:
      case CDTIMETYPE:
      case CINVTYPE:
	if (!e->flags & EF_NOTONTSS)
	{
	    e->flags|=EF_NOTONTSS;
	    return e->val.string;
	}
    }
    return NULL;
}

/*
** TSS free
*/
void rxu_tssfree(p)
char *p;
{
    if (p)
	fgw_tssfree(&pstate->exphead, p);
}

/*
** expression types and comparisons
**
** determines overall expression type
*/
int rxu_exprtype(int t1, int t2)
{
    if (t1==CDTIMETYPE || t2==CDTIMETYPE)
	return CDTIMETYPE;
    if (t1==CDATETYPE || t2==CDATETYPE)
	return CDATETYPE;
    if (t1==CINVTYPE || t2==CINVTYPE)
	return CINVTYPE;
    if (t1==CMONEYTYPE || t2==CMONEYTYPE)
	return CMONEYTYPE;
    if (t1==CDECIMALTYPE || t2==CDECIMALTYPE)
	return CDECIMALTYPE;
    if (t1==CDOUBLETYPE || t2==CDOUBLETYPE)
	return CDOUBLETYPE;
    if (t1==CINTTYPE || t2==CINTTYPE)
	return CINTTYPE;
    return CSTRINGTYPE;
}

/*
** determines overall expression type for arithmetic operators
*/
int rxu_optype(exprstack_t *s1, exprstack_t *s2, exprstack_t **sl, exprstack_t **sr)
{
    int t;

    if ((t=rxu_exprtype(s1->type, s2->type))==s1->type)
    {
	*sl=s1;
	*sr=s2;
    }
    else
    {
	*sl=s2;
	*sr=s1;
    }
    return t;
}

/*
** compares r1 & r2 converting to type t first
*/
int rxu_compare(int t, exprstack_t *r1, exprstack_t *r2, int *nullind)
{
    int ih1, ih2;
    double fh1, fh2;
    char *sh1, *sh2, sbuf1[STRINGCONVSIZE], sbuf2[STRINGCONVSIZE];
    fgw_dtime_t dt1, dt2, dt3, dt4, *dp1, *dp2;
    fgw_intrvl_t in1, in2, in3, in4, *ip1, *ip2;
    fgw_dec_t *decp1, *decp2, dec1, dec2;
    int r, q;
    int d1, d2;
    int n1, n2;

    switch (t)
    {
      case CDATETYPE:
	d1=rxu_todate(r1, &n1);
	d2=rxu_todate(r2, &n2);
	if (*nullind=n1||n2)
	    r=0;
	else
	    r=(d1-d2);
	break;
      case CINTTYPE:
	ih1=rxu_toint(r1, &n1);
	ih2=rxu_toint(r2, &n2);
	*nullind=n1||n2;
	r=(ih1-ih2);
	break;
      case CDECIMALTYPE:
      case CMONEYTYPE:
	decp1=rxu_todecimal(r1, &dec1, &n1);
	decp2=rxu_todecimal(r2, &dec2, &n2);
	if (*nullind=n1||n2)
	    r=0;
	else
	    r=deccmp(decp1, decp2);
	break;
      case CDOUBLETYPE:
	fh1=rxu_todouble(r1, &n1);
	fh2=rxu_todouble(r2, &n2);
	*nullind=n1||n2;
	r=(fh1>fh2? 1: (fh1<fh2? -1: 0));
	break;
      case CSTRINGTYPE:
	sh1=rxu_tostring(r1, (char *) &sbuf1, &n1);
	sh2=rxu_tostring(r2, (char *) &sbuf2, &n2);
	*nullind=n1||n2;
	r=fgw_strcmp(sh1, sh2);
	break;
      case CDTIMETYPE:
	dp1=rxu_todtime(r1, &dt1, -1, &n1);
	dp2=rxu_todtime(r2, &dt2, -1, &n2);
	if (*nullind=n1||n2)
	    r=0;
	else
	{
	    q=rxu_qualifier(dp1->dt_qual, dp2->dt_qual, 0);
	    dt3.dt_qual=q;
	    status=dtextend(dp1, &dt3);
	    dt4.dt_qual=q;
	    status=dtextend(dp2, &dt4);
#ifdef USE_INFORMIX
	    r=deccmp(&dt3.dt_dec, &dt4.dt_dec);
#else
	    r=(dt3.dt_usec>dt4.dt_usec)-(dt3.dt_usec<dt4.dt_usec);
#endif
	}
	break;
      case CINVTYPE:
	ip1=rxu_toinv(r1, &in1, -1, &n1);
	ip2=rxu_toinv(r2, &in2, -1, &n2);
	if (*nullind=n1||n2)
	    r=0;
	else
	{
	    q=rxu_qualifier(ip1->in_qual, ip2->in_qual, 1);
/*
** check correct qualifier range
*/
	    if (TU_START(q)<TU_DAY && TU_END(q)>=TU_DAY)
		return RC_IDTIV;
	    else
	    {
		in3.in_qual=q;
		IGNORE invextend(ip1, &in3);
		in4.in_qual=q;
		IGNORE invextend(ip2, &in4);
#ifdef USE_INFORMIX
		r=deccmp(&in3.in_dec, &in4.in_dec);
#else
		if (in3.in_month!=in4.in_month)
		    r=in3.in_month>in4.in_month? 1: -1;
		else
		    r=(in3.in_usec>in4.in_usec)-(in3.in_usec<in4.in_usec);
#endif
	    }
	}
    }
    return r;
}

/*
** Decimal and money
**
** add two decimals
*/
int rxu_decadd(fgw_dec_t *d1, fgw_dec_t *d2, fgw_dec_t *dr)
{
    return decadd(d1, d2, dr);
}

/*
** subtract two decimals
*/
int rxu_decsub(fgw_dec_t *d1, fgw_dec_t *d2, fgw_dec_t *dr)
{
    return decsub(d1, d2, dr);
}

/*
** multiply two decimals
*/
int rxu_decmul(fgw_dec_t *d1, fgw_dec_t *d2, fgw_dec_t *dr)
{
    return decmul(d1, d2, dr);
}

/*
** divide two decimals
*/
int rxu_decdiv(fgw_dec_t *d1, fgw_dec_t *d2, fgw_dec_t *dr)
{
    return decdiv(d1, d2, dr);
}

/*
** get decimal precision
*/
#ifdef USE_INFORMIX
int rxu_decgetprec(fgw_dec_t *d)
{
    return (d->dec_ndgts>d->dec_exp? d->dec_ndgts: d->dec_exp)*2;
}

/*
** get decimal scale
*/
int rxu_decgetscale(fgw_dec_t *d)
{
    if (d->dec_ndgts>=d->dec_exp)
	return (d->dec_ndgts-d->dec_exp)/2;
    else
	return 0;
}

/*
** get decimal sign
*/
int rxu_decgetsign(fgw_dec_t *d)
{
    return (d->dec_pos>0? 1: -1);
}

/*
** get decimal digit
*/
int rxu_decgetdigit(fgw_dec_t *d, int *p)
{
    int max=(d->dec_ndgts>d->dec_exp? d->dec_ndgts: d->dec_exp);
    int odd=(*p & 1);
    int idx=*p>>1;

    (*p)++;
    if (idx<0 || idx>=max)
	return -1;
    else if (idx>=d->dec_ndgts)
	return 0;
    else if (odd)
	return d->dec_dgts[idx] % 10;
    return d->dec_dgts[idx]/10;
}

#define DEC_ADDDIGIT	0x80
/*
** set decimal precision - start with this
*/
int rxu_decsetprec(fgw_dec_t *d, int p)
{
    if (p<0 || p>DECSIZE)
	return -1;

    memset(d, 0, sizeof(fgw_dec_t));
    d->dec_ndgts=p;
    return 0;
}

/*
** set decimal scale - this follows precision
*/
int rxu_decsetscale(fgw_dec_t *d, int s)
{
    if (s<0 ||s>d->dec_ndgts)
	return -1;
    d->dec_exp=d->dec_ndgts-s;

    /* ouch, we have to add a leading 0 */
    if (d->dec_exp & 1)
    {
	d->dec_exp|=DEC_ADDDIGIT;

	/* and a trailing digit */
	if (!(d->dec_ndgts & 1))
	    d->dec_ndgts++;
    }

    /* no digit shifting required */
    else
    {

        /* we have to add a trailing 0 to the scale */
	if (d->dec_ndgts & 1)
	     d->dec_ndgts+=1;

        /* but otherwise no digit shifting required */
	d->dec_exp/=2;
	d->dec_ndgts/=2;
    }
    return 0;
}

/*
** set decimal digit - precision and scale must have been set
** position is for our internal use and caller must have their
** own counter
*/
int rxu_decsetdigit(fgw_dec_t *d, int n, int *p)
{
    int odd=(*p & 1);
    int idx=*p>>1;

/*
** deal with odd length integer part
** we have already made the scale even
*/
    if (d->dec_exp & DEC_ADDDIGIT)
    {
	d->dec_exp&=~DEC_ADDDIGIT;
	if (*p!=0)
	    return -1;
/*
** if the first digit is non zero with add a zero in front
*/
	if (n!=0)
	{
	    *p=2;
	    d->dec_dgts[0]=n;
	    d->dec_ndgts=(d->dec_ndgts+1)/2;
	    d->dec_exp=(d->dec_exp+1)/2;
	}
/*
** otherwise we ditch a digit
*/
	else
	{
	    d->dec_ndgts/=2;
	    d->dec_exp/=2;
	}
	return 0;
    }
/*
** skip non significant zeros
*/
    if (*p==2 && d->dec_dgts[0]==0)
    {
	d->dec_exp--;
	d->dec_ndgts--;
	idx--;
	*p=0;
    }
    (*p)++;
    if (idx<0 || idx>=d->dec_ndgts || n<0 || n>9)
	return -1;
    if (odd)
	d->dec_dgts[idx]+=n;
    else
	d->dec_dgts[idx]+=(n*10);
    return 0;
}

/*
** set decimal sign - whenever
*/
int rxu_decsetsign(fgw_dec_t *d, int s)
{
    if (s>0)
	d->dec_pos=1;
    else
	d->dec_pos=0;
    return 0;
}

#else
int rxu_decgetprec(fgw_dec_t *d)
{
    int whole=d->weight+1;

    return (whole>0? whole: 0)+d->dscale;
}

int rxu_decgetscale(fgw_dec_t *d)
{
    return d->dscale;
}

int rxu_decgetsign(fgw_dec_t *d)
{
    return d->sign==NUMERIC_NEG? -1: 1;
}

int rxu_decgetdigit(fgw_dec_t *d, int *p)
{
    int i=(*p)++;

    if (i<0 || i>=rxu_decgetprec(d))
	return -1;
    if (d->weight<0)
	i+=d->weight+1;
    return i>=0 && i<d->ndigits? d->digits[i]: 0;
}

int rxu_decsetprec(fgw_dec_t *d, int p)
{
    if (p<0 || p>FGW_DEC_DIGITS)
	return -1;
    memset(d, 0, sizeof(*d));
    d->ndigits=p;
    d->weight=p-1;
    return 0;
}

int rxu_decsetscale(fgw_dec_t *d, int s)
{
    if (s<0 || s>d->ndigits)
	return -1;
    d->weight=d->ndigits-s-1;
    d->dscale=d->rscale=s;
    return 0;
}

int rxu_decsetdigit(fgw_dec_t *d, int n, int *p)
{
    int i=(*p)++;

    if (i<0 || i>=d->ndigits || n<0 || n>9)
	return -1;
    d->digits[i]=n;
    return 0;
}

int rxu_decsetsign(fgw_dec_t *d, int s)
{
    d->sign=s<0? NUMERIC_NEG: NUMERIC_POS;
    return 0;
}
#endif

/*
** Datetimes and intervals
**
** determines largest qualifier for 2 intervals or datetimes
*/
static int rxu_qualifier(int q1, int q2, int i)
{
    int s1, s2, s, l1, l2, e;

    e=TU_END(q1);
    if (e<TU_END(q2))
	e=TU_END(q2);
    s1=TU_START(q1);
    s2=TU_START(q2);
    if (s1>s2)
	s=s2;
    else
	s=s1;
/*
**  for intervals we need to work out the length as well
*/
    if (i)
    {
	l1=TU_FLEN(q1);
	l2=TU_FLEN(q2);
	if (s1==s2 && l2>l1)
	    l1=l2;
	return TU_IENCODE(l1+1, s, e);
    }
    else
	return TU_DTENCODE(s, e);
}

#ifdef NEED_DTINVS
/*
**  need our homegrown invextend
*/
static int invextend(fgw_intrvl_t *ii, fgw_intrvl_t *oi)
{
    int q;

    q=oi->in_qual;
/* FIXME: using 4gl internals */
    pushinv(ii);
    popinv(oi, q);
    return status;
}

/*
**  need our homegrown dtaddinv
*/
static int dtaddinv(fgw_dtime_t *id, fgw_intrvl_t *ii, fgw_dtime_t *od)
{
    int q;

    q=id->dt_qual;
/* FIXME: using 4gl internals */
    pushdtime(id);
    pushinv(ii);
    _doadd();
    popdtime(od, q);
    return status;
}

/*
**  need our homegrown dtsub
*/
static int dtsub(fgw_dtime_t *id, fgw_dtime_t *id2, fgw_intrvl_t *oi)
{
    int q;

    q=oi->in_qual;
/* FIXME: using 4gl internals */
    pushdtime(id);
    pushdtime(id2);
    _dosub();
    popinv(oi, q);
    return status;
}

/*
**  need our homegrown dtsubinv
*/
static int dtsubinv(fgw_dtime_t *id, fgw_intrvl_t *ii, fgw_dtime_t *od)
{
    int q;

    q=id->dt_qual;
/* FIXME: using 4gl internals */
    pushdtime(id);
    pushinv(ii);
    _dosub();
    popdtime(od, q);
    return status;
}

/*
**  need our homegrown invmuldbl
*/
static int invmuldbl(fgw_intrvl_t *ii, double f, fgw_intrvl_t *oi)
{
    int q;

    q=ii->in_qual;
/* FIXME: using 4gl internals */
    pushinv(ii);
    pushdub(&f);
    _domult();
    popinv(oi, q);
    return status;
}

/*
**  need our homegrown invdivdbl
*/
static int invdivdbl(fgw_intrvl_t *ii, double f, fgw_intrvl_t *oi)
{
    int q;

    q=ii->in_qual;
/* FIXME: using 4gl internals */
    pushinv(ii);
    pushdub(&f);
    _dodiv();
    popinv(oi, q);
    return status;
}

/*
**  need our homegrown invdivinv
*/
static int invdivinv(fgw_intrvl_t *ii, fgw_intrvl_t *ii2, double *of)
{
/* FIXME: using 4gl internals */
/* FIXME: apparently always yields null with 4.x */
    pushinv(ii);
    pushinv(ii2);
    _dodiv();
    popdub(of);
    return status;
}
#endif

/*
**  need our homegrown inadd
*/
int rxu_inadd(fgw_intrvl_t *ii, fgw_intrvl_t *ii2, fgw_intrvl_t *oi)
{
#ifndef USE_INFORMIX
    status=pg_add_intervals(ii, ii2, oi, 0);
#elif defined(I4GLVER)
    int q;

    q=oi->in_qual;
    pushinv(ii);
    pushinv(ii2);
    _doadd();
    popinv(oi, q);
#else
    fgw_dtime_t d1, d2, d3;

    d2.dt_qual=TU_DTENCODE(TU_YEAR, TU_YEAR);
    IGNORE dtcvasc("0", &d2);
    d1.dt_qual=TU_DTENCODE(TU_YEAR, TU_END(oi->in_qual));
    IGNORE dtextend(&d2, &d1);
    status=dtaddinv(&d1, ii, &d2);
    status=dtaddinv(&d2, ii2, &d3);
    status=dtsub(&d3, &d1, oi);
#endif
    return status;
}

/*
**  need our homegrown insub
*/
int rxu_insub(fgw_intrvl_t *ii, fgw_intrvl_t *ii2, fgw_intrvl_t *oi)
{
#ifndef USE_INFORMIX
    status=pg_add_intervals(ii, ii2, oi, 1);
#elif defined(I4GLVER)
    int q;

    q=oi->in_qual;
    pushinv(ii);
    pushinv(ii2);
    _dosub();
    popinv(oi, q);
#else
    fgw_dtime_t d1, d2, d3;

    d2.dt_qual=TU_DTENCODE(TU_YEAR, TU_YEAR);
    IGNORE dtcvasc("0", &d2);
    d1.dt_qual=TU_DTENCODE(TU_YEAR, TU_END(oi->in_qual));
    IGNORE dtextend(&d2, &d1);
    status=dtaddinv(&d1, ii, &d2);
    status=dtsubinv(&d2, ii2, &d3);
    status=dtsub(&d3, &d1, oi);
#endif
    return status;
}

/*
** does datetime interval addition
*/
void rxu_dtaddinv(exprstack_t *r1, exprstack_t *r2, exprstack_t *rs)
{
    int n1, n2;
    fgw_dtime_t *dp1, dt1, dte;
    fgw_intrvl_t *ip1, in1;

    dp1=rxu_todtime(r1, &dt1, -1, &n1);
    ip1=rxu_toinv(r2, &in1, -1, &n2);
/*
**  need to extend the resulting datetime
*/
    dte.dt_qual=rxu_qualifier(dp1->dt_qual, ip1->in_qual, 0);
    status=dtextend(dp1, &dte);
    if (!(rs->val.datetime=(fgw_dtime_t *)
	fgw_smalloc(sizeof(fgw_dtime_t))))
	status=RC_NOMEM;
    else
    {
	rs->type=CDTIMETYPE;
	if (n1||n2)
	    rxu_setnull(rs, CDTIMETYPE);
	else
	    status=dtaddinv(&dte, ip1, rs->val.datetime);
    }
}

/*
** does datetime interval subtraction
*/
void rxu_dtsubinv(exprstack_t *r1, exprstack_t *r2, exprstack_t *rs)
{
    int n1, n2;
    fgw_dtime_t *dp1, dt1, dte;
    fgw_intrvl_t *ip1, in1;

    dp1=rxu_todtime(r1, &dt1, -1, &n1);
    ip1=rxu_toinv(r2, &in1, -1, &n2);
/*
**  need to extend the resulting datetime
*/
    dte.dt_qual=rxu_qualifier(dp1->dt_qual, ip1->in_qual, 0);
    status=dtextend(dp1, &dte);
    if (!(rs->val.datetime=(fgw_dtime_t *)
	fgw_smalloc(sizeof(fgw_dtime_t))))
	status=RC_NOMEM;
    else
    {
	rs->type=CDTIMETYPE;
	if (n1||n2)
	    rxu_setnull(rs, CDTIMETYPE);
	else
	    status=dtsubinv(&dte, ip1, rs->val.datetime);
    }
}

/*
** does datetime datetime subtraction
*/
void rxu_dtsub(exprstack_t *r1, exprstack_t *r2, exprstack_t *rs)
{
    int n1, n2;
    fgw_dtime_t *dp1, *dp2, dt1, dt2;

    dp1=rxu_todtime(r1, &dt1, -1, &n1);
    dp2=rxu_todtime(r2, &dt2, -1, &n2);
    if (!(rs->val.interval=(fgw_intrvl_t *)
	fgw_smalloc(sizeof(fgw_intrvl_t))))
	status=RC_NOMEM;
    else
    {
	rs->type=CINVTYPE;
/*
**  need to initialize the resulting interval qualifier
**  FIXME: as there's no way in the syntax to specify the class, we will use
**  day to ...
*/
	rs->val.interval->in_qual=rxu_qualifier(dp1->dt_qual, dp2->dt_qual, 0);
	if (TU_START(rs->val.interval->in_qual)<TU_DAY)
	    rs->val.interval->in_qual=TU_IENCODE(5, TU_DAY,
					TU_END(rs->val.interval->in_qual));
	if (n1||n2)
	    rxu_setnull(rs, CINVTYPE);
	else
	    status=dtsub(dp1, dp2, rs->val.interval);
    }
}

/*
**  prepares for interval addition/subtraction
*/
int rxu_inaddsub(exprstack_t *i1, exprstack_t *i2,
		 fgw_intrvl_t *oi1, fgw_intrvl_t *oi2, exprstack_t *rs)
{
    int n1, n2, q;
    fgw_intrvl_t *ip1, *ip2, in1, in2;

    ip1=rxu_toinv(i1, &in1, -1, &n1);
    ip2=rxu_toinv(i2, &in2, -1, &n2);
    rs->type=CINVTYPE;
    if (!(rs->val.interval=(fgw_intrvl_t *) fgw_smalloc(sizeof(fgw_intrvl_t))))
    {
	status=RC_NOMEM;
	return 0;
    }
    if (n1||n2)
    {
	rxu_setnull(rs, CINVTYPE);
	return 0;
    }
    else
    {
	oi1->in_qual=rxu_qualifier(ip1->in_qual, ip2->in_qual, 1);
	oi2->in_qual=oi1->in_qual;
	rs->val.interval->in_qual=oi1->in_qual;
	if (status=invextend(ip1, oi1))
	   return 0;
	status=invextend(ip2, oi2);
	return !status;
    }
}

/*
** returns the current time
*/
void rxu_current(exprstack_t *e, int q)
{
     e->val.datetime->dt_qual=q;
     dtcurrent(e->val.datetime);
}

/*
** returns today
*/
void rxu_today(exprstack_t *e)
{
    e->type=CDATETYPE;
    rtoday(&e->val.intvalue);
}

/*
** returns weekday
*/
int rxu_weekday(exprstack_t *e, int *isnull)
{
    *isnull=rxu_isnull(e);
    if (*isnull)
	return -1;
    else
	return rdayofweek(e->val.intvalue);
}

/*
** returns date split in mdy parts
*/
void rxu_mdy(exprstack_t *e, short mdy[3], int *isnull)
{
    int d;

    d=rxu_todate(e, isnull);
    if (!*isnull)
	rjulmdy(d, mdy);
}

/*
** multiply an interval by a double
*/
int rxu_invmuldbl(fgw_intrvl_t *i, double f, fgw_intrvl_t *ir)
{
    return invmuldbl(i, f, ir);
}

/*
** divide an interval by a double
*/
int rxu_invdivdbl(fgw_intrvl_t *i, double f, fgw_intrvl_t *ir)
{
    return invdivdbl(i, f, ir);
}

/*
** divide an interval by an interval
*/
int rxu_invdivinv(fgw_intrvl_t *i1, fgw_intrvl_t *i2, double *r)
{
    return invdivinv(i1, i2, r);
}
