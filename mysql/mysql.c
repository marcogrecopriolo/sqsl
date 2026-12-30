/*
	MYSQL.c  -  SQSL interpreter MySQL/MariaDB dynamic sql driver

	The 4glWorks application framework
	The Structured Query Scripting Language
	Copyright (C) 1992-2026 Marco Greco (marcogrecopriolo@gmail.com)

	Initial release: Dec 26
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

/* FIXME default connection */
/* FIXME with hold cursors */

#include "cosdc.h"
#include <errno.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql.h>
#include "ccmnc.h"
#include "chstc.h"
#include "csqrc.h"
#include "crxuc.h"
#include "crqxd.h"
#include "cxslc.h"

/*
** MySQL 8.0 removed my_bool in favour of bool, while MariaDB Connector/C
** keeps my_bool (as char) even when MYSQL_VERSION_ID >= 80000.
*/
#if defined(MARIADB_VERSION_ID) || defined(MARIADB_BASE_VERSION) || MYSQL_VERSION_ID < 80000
typedef my_bool fgw_my_bool;
#else
typedef bool fgw_my_bool;
#endif

#ifndef BINARY_FLAG
#define BINARY_FLAG 128
#endif
#ifndef MYSQL_BINARY_CHARSET
#define MYSQL_BINARY_CHARSET 63
#endif

#define CNVSTRSIZE 64
#define INITSTRBUF 1024
#define MAXSTRBUF  4096
#define MAXBLOBSIZE (10*1024*1024)
#define COLNAMESIZE 256
#define ERRBUFLEN 256

typedef struct mysqlcol
{
    char colname[COLNAMESIZE];
    enum enum_field_types sqltype;
    unsigned long maxlen;
    unsigned int decimals;
    unsigned int flags;
    unsigned int charsetnr;
    fgw_my_bool is_null;
    fgw_my_bool is_err;
    unsigned long rlen;
    char *buf;
    size_t bufsize;
    fgw_dtime_t dtval;
    fgw_dec_t decval;
    int converted;
} mysqlcol_t;

typedef struct mysqlin
{
    fgw_my_bool is_null;
    unsigned long len;
    char strbuf[CNVSTRSIZE];
    int ival;
    double dval;
    int type;
    char *ptr;
} mysqlin_t;

typedef struct fgw_mysqlstmt
{
    MYSQL *conn;
    MYSQL_STMT *stmt;
    int colcount;
    mysqlcol_t *cols;
    MYSQL_BIND *outbind;
    int phcount;
    int inentries;
    mysqlin_t *in;
    MYSQL_BIND *inbind;
    exprstack_t *exprlist;
} fgw_mysqlstmttype;

static char errbuf[ERRBUFLEN];
static int errbuflen, sqlcode;

XSL_STATE

/*
**  initialize shared object
*/
DLLDECL int sqd_init(XSL_PARMS)
{
    XSL_SETSTATE
    if (mysql_library_init(0, NULL, NULL))
    {
	errno=EIO;
	return -1;
    }
    return SO_MASK|SO_SRCFLG|SO_TYPEABI;
}

static void sqd_zeroca(ca_t *ca)
{
    memset(ca, 0, sizeof(ca_t));
    sqlcode=0;
    errbuflen=0;
    errbuf[0]='\0';
}

static void sqd_fillca_conn(ca_t *ca, MYSQL *conn)
{
    const char *msg;

    sqlcode=(int) mysql_errno(conn);
    msg=mysql_error(conn);
    if (msg)
    {
	strncpy(errbuf, msg, ERRBUFLEN-1);
	errbuf[ERRBUFLEN-1]='\0';
	errbuflen=(int) strlen(errbuf);
    }
    else
    {
	errbuf[0]='\0';
	errbuflen=0;
    }
    ca->sqlcode=sqlcode;
}

static void sqd_fillca_stmt(ca_t *ca, MYSQL_STMT *stmt)
{
    const char *msg;

    sqlcode=(int) mysql_stmt_errno(stmt);
    msg=mysql_stmt_error(stmt);
    if (msg)
    {
	strncpy(errbuf, msg, ERRBUFLEN-1);
	errbuf[ERRBUFLEN-1]='\0';
	errbuflen=(int) strlen(errbuf);
    }
    else
    {
	errbuf[0]='\0';
	errbuflen=0;
    }
    ca->sqlcode=sqlcode;
}

/*
**  parse connection string:
**    "db"              -> localhost, default port, database db
**    "/db"             -> localhost, default port, database db
**    "host/db"         -> host, default port, database db
**    "host:port/db"    -> host, port, database db
**    "host:port"       -> host, port, no default database
*/
static void parse_conn(char *buf, char **host, unsigned int *port, char **db)
{
    char *slash, *colon;

    *host=NULL;
    *port=0;
    *db=NULL;
    if (!buf || !*buf)
	return;
    slash=strchr(buf, '/');
    if (slash)
    {
	*slash='\0';
	if (slash[1])
	    *db=slash+1;
	if (*buf)
	    *host=buf;
    }
    else if (strchr(buf, ':'))
	*host=buf;
    else
    {
	*db=buf;
	return;
    }
    if (*host && (colon=strrchr(*host, ':')))
    {
	*colon='\0';
	*port=(unsigned int) atoi(colon+1);
	if (!**host)
	    *host=NULL;
    }
}

/*
**  connect to an engine
*/
DLLDECL void sqd_connect(char *host, char *as, char *user, char *passwd,
			 char *opt, ca_t *ca, char **private_area)
{
    char *h, *hcopy, *chost, *cdb;
    unsigned int cport;
    MYSQL *conn;

    sqd_zeroca(ca);
    h=as && !host? as: host;
    if (!h)
    {
	ca->sqlcode=RC_NIMPL;
	return;
    }
    if (opt)
	for (; *opt; opt++)
	    if (*opt != ' ')
	    {
		ca->sqlcode=RC_NIMPL;
		return;
	    }
    if (!(hcopy=(char *) malloc(strlen(h)+1)))
    {
	ca->sqlcode=RC_NOMEM;
	return;
    }
    strcpy(hcopy, h);
    parse_conn(hcopy, &chost, &cport, &cdb);
    if (!(conn=mysql_init(NULL)))
    {
	free(hcopy);
	ca->sqlcode=RC_NOMEM;
	return;
    }
    if (!mysql_real_connect(conn, chost, user, passwd, cdb, cport, NULL, 0))
    {
	sqd_fillca_conn(ca, conn);
	mysql_close(conn);
	free(hcopy);
	return;
    }
    free(hcopy);
    if (mysql_autocommit(conn, 0))
    {
	sqd_fillca_conn(ca, conn);
	mysql_close(conn);
	return;
    }
    if ((*private_area=(char *) malloc(sizeof(MYSQL *))))
	memcpy(*private_area, &conn, sizeof(MYSQL *));
    else
    {
	mysql_close(conn);
	ca->sqlcode=RC_NOMEM;
    }
}

/*
** set current connection
*/
DLLDECL void sqd_setconnection(char *host, char *name, ca_t *ca, char *private_area)
{
    if (!host && !name)
	ca->sqlcode=RC_NIMPL;
    else
	ca->sqlcode=0;
}

/*
** disconnect from engine
*/
DLLDECL void sqd_disconnect(char *host, char *name, ca_t *ca, char *private_area)
{
    if (host==(void *) -1 || name==(void *) -1)
	return;					/* functionality is obsolete */
    else if (!host && !name)
	ca->sqlcode=RC_NIMPL;
    else if (private_area)
    {
	MYSQL *conn=*((MYSQL **) private_area);

	sqd_zeroca(ca);
	IGNORE mysql_rollback(conn);
	mysql_close(conn);
	free(private_area);
    }
    else
	ca->sqlcode=EINVAL;
}

/*
**  instantiate stmt structure
*/
DLLDECL fgw_mysqlstmttype *sqd_newstatement()
{
    fgw_mysqlstmttype *st;

    if ((st=(fgw_mysqlstmttype *) malloc(sizeof(fgw_mysqlstmttype)))!=NULL)
	memset(st, 0, sizeof(fgw_mysqlstmttype));
    return st;
}

/*
**  free used statement resources
*/
DLLDECL void sqd_freestatement(fgw_stmttype *st, int clean)
{
    fgw_mysqlstmttype *st_p;
    int i;

    if (st && (st_p=(fgw_mysqlstmttype *) st->sqlstmt))
    {
	if (clean && st_p->stmt)
	    IGNORE mysql_stmt_close(st_p->stmt);
	if (st_p->cols)
	{
	    for (i=0; i<st_p->colcount; i++)
		if (st_p->cols[i].buf)
		    free(st_p->cols[i].buf);
	    free(st_p->cols);
	}
	if (st_p->outbind)
	    free(st_p->outbind);
	if (st_p->inbind)
	    free(st_p->inbind);
	if (st_p->in)
	    free(st_p->in);
	if (st_p->exprlist)
	    free(st_p->exprlist);
	free(st_p);
    }
}

/*
**  mark statement resources for later usage
*/
DLLDECL void sqd_closestatement(fgw_stmttype *st)
{
    fgw_mysqlstmttype *st_p;

    if (st && (st_p=(fgw_mysqlstmttype *) st->sqlstmt) &&
	st->curstate>=ST_NEWLYOPENED)
    {
	IGNORE mysql_stmt_free_result(st_p->stmt);
	IGNORE mysql_stmt_reset(st_p->stmt);
	st->curstate=ST_DECLARED;
    }
}

/*
** set cursor name (unsupported by MySQL C API)
*/
DLLDECL void sqd_setcursor(fgw_stmttype *st, char *curs)
{
}

static int alloc_colbuf(mysqlcol_t *col, size_t sz)
{
    char *p;

    if (sz>MAXBLOBSIZE+1)
	sz=MAXBLOBSIZE+1;
    if (sz<1)
	sz=1;
    if (!(p=(char *) realloc(col->buf, sz)))
	return -1;
    col->buf=p;
    col->bufsize=sz;
    return 0;
}

static void sqd_describe(fgw_stmttype *st, MYSQL_RES *meta)
{
    fgw_mysqlstmttype *st_p=(fgw_mysqlstmttype *) st->sqlstmt;
    MYSQL_FIELD *fields;
    int i;
    mysqlcol_t *c;
    MYSQL_BIND *b;
    exprstack_t *e;

    sqd_zeroca(st->ca);
    st_p->colcount=(int) mysql_num_fields(meta);
    fields=mysql_fetch_fields(meta);
    if (!(st_p->exprlist=(exprstack_t *) calloc(st_p->colcount, sizeof(exprstack_t))) ||
	!(st_p->cols=(mysqlcol_t *) calloc(st_p->colcount, sizeof(mysqlcol_t))) ||
	!(st_p->outbind=(MYSQL_BIND *) calloc(st_p->colcount, sizeof(MYSQL_BIND))))
    {
	st->ca->sqlcode=RC_NOMEM;
	return;
    }
    for (i=0, c=st_p->cols, b=st_p->outbind, e=st_p->exprlist;
	 i<st_p->colcount; i++, c++, b++, e++)
    {
	MYSQL_FIELD *f=&fields[i];
	size_t bsz;

	strncpy(c->colname, f->name? f->name: "", COLNAMESIZE-1);
	c->colname[COLNAMESIZE-1]='\0';
	c->sqltype=f->type;
	c->maxlen=f->length;
	c->decimals=f->decimals;
	c->flags=f->flags;
	c->charsetnr=f->charsetnr;
	b->is_null=&c->is_null;
	b->length=&c->rlen;
	b->error=&c->is_err;
	switch (f->type)
	{
	  case MYSQL_TYPE_TINY:
	  case MYSQL_TYPE_SHORT:
	  case MYSQL_TYPE_INT24:
	  case MYSQL_TYPE_LONG:
	  case MYSQL_TYPE_LONGLONG:
	  case MYSQL_TYPE_YEAR:
	    e->type=CINTTYPE;
	    b->buffer_type=MYSQL_TYPE_LONG;
	    b->buffer=&e->val.intvalue;
	    b->buffer_length=sizeof(int);
	    break;
	  case MYSQL_TYPE_FLOAT:
	  case MYSQL_TYPE_DOUBLE:
	    e->type=CDOUBLETYPE;
	    b->buffer_type=MYSQL_TYPE_DOUBLE;
	    b->buffer=&e->val.real;
	    b->buffer_length=sizeof(double);
	    break;
	  case MYSQL_TYPE_DECIMAL:
	  case MYSQL_TYPE_NEWDECIMAL:
	    e->type=CDECIMALTYPE;
	    e->val.decimal=&c->decval;
	    bsz=CNVSTRSIZE;
	    if (f->length+2>bsz)
		bsz=f->length+2;
	    if (alloc_colbuf(c, bsz))
	    {
		st->ca->sqlcode=RC_NOMEM;
		return;
	    }
	    b->buffer_type=MYSQL_TYPE_STRING;
	    b->buffer=c->buf;
	    b->buffer_length=(unsigned long) c->bufsize;
	    break;
	  case MYSQL_TYPE_DATE:
	    e->type=CDATETYPE;
	    if (alloc_colbuf(c, CNVSTRSIZE))
	    {
		st->ca->sqlcode=RC_NOMEM;
		return;
	    }
	    b->buffer_type=MYSQL_TYPE_STRING;
	    b->buffer=c->buf;
	    b->buffer_length=(unsigned long) c->bufsize;
	    break;
	  case MYSQL_TYPE_TIME:
	  case MYSQL_TYPE_DATETIME:
	  case MYSQL_TYPE_TIMESTAMP:
	    e->type=CDTIMETYPE;
	    e->val.datetime=&c->dtval;
	    if (alloc_colbuf(c, CNVSTRSIZE))
	    {
		st->ca->sqlcode=RC_NOMEM;
		return;
	    }
	    b->buffer_type=MYSQL_TYPE_STRING;
	    b->buffer=c->buf;
	    b->buffer_length=(unsigned long) c->bufsize;
	    break;
	  case MYSQL_TYPE_TINY_BLOB:
	  case MYSQL_TYPE_BLOB:
	  case MYSQL_TYPE_MEDIUM_BLOB:
	  case MYSQL_TYPE_LONG_BLOB:
	    if (f->charsetnr==MYSQL_BINARY_CHARSET)
	    {
		e->type=FGWBYTETYPE;
		b->buffer_type=MYSQL_TYPE_BLOB;
	    }
	    else
	    {
		e->type=CSTRINGTYPE;
		b->buffer_type=MYSQL_TYPE_STRING;
	    }
	    bsz=f->length+1;
	    if (bsz<INITSTRBUF)
		bsz=INITSTRBUF;
	    if (bsz>MAXSTRBUF)
		bsz=MAXSTRBUF;
	    if (alloc_colbuf(c, bsz))
	    {
		st->ca->sqlcode=RC_NOMEM;
		return;
	    }
	    e->val.string=c->buf;
	    b->buffer=c->buf;
	    b->buffer_length=(unsigned long) c->bufsize;
	    break;
	  case MYSQL_TYPE_BIT:
	    e->type=FGWBYTETYPE;
	    bsz=f->length>0? f->length: 8;
	    if (alloc_colbuf(c, bsz))
	    {
		st->ca->sqlcode=RC_NOMEM;
		return;
	    }
	    e->val.string=c->buf;
	    b->buffer_type=MYSQL_TYPE_BLOB;
	    b->buffer=c->buf;
	    b->buffer_length=(unsigned long) c->bufsize;
	    break;
	  default:
	    e->type=CSTRINGTYPE;
	    bsz=f->length+1;
	    if (bsz<64)
		bsz=64;
	    if (bsz>MAXSTRBUF)
		bsz=MAXSTRBUF;
	    if (alloc_colbuf(c, bsz))
	    {
		st->ca->sqlcode=RC_NOMEM;
		return;
	    }
	    e->val.string=c->buf;
	    b->buffer_type=MYSQL_TYPE_STRING;
	    b->buffer=c->buf;
	    b->buffer_length=(unsigned long) c->bufsize;
	    break;
	}
    }
    if (mysql_stmt_bind_result(st_p->stmt, st_p->outbind))
    {
	sqd_fillca_stmt(st->ca, st_p->stmt);
	return;
    }
    st->options|=SO_STATICBUF;
    st->ca->sqlcode=0;
}

/*
**  prepare statement
*/
DLLDECL void sqd_prepare(fgw_stmttype *st, char *query)
{
    fgw_mysqlstmttype *st_p;
    MYSQL *conn;
    MYSQL_RES *meta;

    if (st && st->curstate==ST_UNINITIALIZED &&
	(st_p=(fgw_mysqlstmttype *) st->sqlstmt))
    {
	sqd_zeroca(st->ca);
	if ((st->options & SO_WITHHOLD))
	{
	    st->ca->sqlcode=RC_NIMPL;
	    return;
	}
	conn=*((MYSQL **) st->con->private_area);
	st_p->conn=conn;
	if (!(st_p->stmt=mysql_stmt_init(conn)))
	{
	    sqd_fillca_conn(st->ca, conn);
	    return;
	}
	if (mysql_stmt_prepare(st_p->stmt, query, (unsigned long) strlen(query)))
	{
	    sqd_fillca_stmt(st->ca, st_p->stmt);
	    IGNORE mysql_stmt_close(st_p->stmt);
	    st_p->stmt=NULL;
	    return;
	}
	if ((meta=mysql_stmt_result_metadata(st_p->stmt)))
	{
	    sqd_describe(st, meta);
	    mysql_free_result(meta);
	    if (st->ca->sqlcode)
		return;
	    st->curstate=ST_DECLARED;
	}
	else
	{
	    st->curstate=ST_EXECUTABLE;
	    st->ca->sqlcode=0;
	}
    }
    else if (st)
	st->ca->sqlcode=RC_INSID;
}

/*
** allocates input bind storage
*/
DLLDECL void sqd_allocateda(fgw_stmttype *st, int entries)
{
    fgw_mysqlstmttype *st_p=(fgw_mysqlstmttype *) st->sqlstmt;
    mysqlin_t *in;
    MYSQL_BIND *b;

    if (!st_p)
    {
	st->ca->sqlcode=RC_INSID;
	return;
    }
    st_p->phcount=0;
    if (st_p->inentries>=entries)
	return;
    if (!(in=(mysqlin_t *) realloc(st_p->in, entries*sizeof(mysqlin_t))))
    {
	st->ca->sqlcode=RC_NOMEM;
	return;
    }
    st_p->in=in;
    if (!(b=(MYSQL_BIND *) realloc(st_p->inbind, entries*sizeof(MYSQL_BIND))))
    {
	st->ca->sqlcode=RC_NOMEM;
	return;
    }
    st_p->inbind=b;
    st_p->inentries=entries;
    memset(st_p->in, 0, entries*sizeof(mysqlin_t));
    memset(st_p->inbind, 0, entries*sizeof(MYSQL_BIND));
}

/*
** sets next placeholder
*/
DLLDECL void sqd_bindda(fgw_stmttype *st, int entry, int type,
			int size, char *value)
{
    fgw_mysqlstmttype *st_p=(fgw_mysqlstmttype *) st->sqlstmt;
    mysqlin_t *in;
    exprstack_t e;
    int ind;

    if (!st_p || entry<0 || entry>=st_p->inentries)
	return;
    st_p->phcount++;
    in=&st_p->in[entry];
    memset(in, 0, sizeof(mysqlin_t));
    in->type=type;
    e.type=type;
    e.length=size;
    if (XSL_CALL(rxu_isnull)(&e))
    {
	in->is_null=1;
	return;
    }
    switch (type)
    {
      case FGWBYTETYPE:
	in->ptr=value;
	in->len=(unsigned long) size;
	break;
      case CINTTYPE:
	in->ival=*(int *) value;
	break;
      case CDOUBLETYPE:
	in->dval=*(double *) value;
	break;
      case CDATETYPE:
	st->options|=SO_BUFCNV;
	e.val.intvalue=*(int *) value;
	in->ptr=XSL_CALL(rxu_topictstring)(&e, in->strbuf, CNVSTRSIZE,
					   "yyyy-mm-dd", CDATETYPE, 0);
	if (XSL_CALL(rxu_isnull)(&e))
	    in->is_null=1;
	else
	    in->len=(unsigned long) strlen(in->ptr);
	break;
      default:
	if (type!=CSTRINGTYPE)
	    st->options|=SO_BUFCNV;
	e.val.string=value;
	in->ptr=XSL_CALL(rxu_tostring)(&e, in->strbuf, &ind);
	if (ind)
	    in->is_null=1;
	else
	    in->len=(unsigned long) strlen(in->ptr);
	break;
    }
}

static int bind_params(fgw_stmttype *st)
{
    fgw_mysqlstmttype *st_p=(fgw_mysqlstmttype *) st->sqlstmt;
    int i;

    if (st_p->phcount<=0)
	return 0;
    memset(st_p->inbind, 0, st_p->phcount*sizeof(MYSQL_BIND));
    for (i=0; i<st_p->phcount; i++)
    {
	mysqlin_t *in=&st_p->in[i];
	MYSQL_BIND *b=&st_p->inbind[i];

	b->is_null=&in->is_null;
	b->length=&in->len;
	if (in->is_null)
	{
	    b->buffer_type=MYSQL_TYPE_NULL;
	    continue;
	}
	switch (in->type)
	{
	  case FGWBYTETYPE:
	    b->buffer_type=MYSQL_TYPE_BLOB;
	    b->buffer=in->ptr;
	    b->buffer_length=in->len;
	    break;
	  case CINTTYPE:
	    b->buffer_type=MYSQL_TYPE_LONG;
	    b->buffer=&in->ival;
	    b->buffer_length=sizeof(int);
	    break;
	  case CDOUBLETYPE:
	    b->buffer_type=MYSQL_TYPE_DOUBLE;
	    b->buffer=&in->dval;
	    b->buffer_length=sizeof(double);
	    break;
	  default:
	    b->buffer_type=MYSQL_TYPE_STRING;
	    b->buffer=in->ptr;
	    b->buffer_length=in->len;
	    break;
	}
    }
    if (mysql_stmt_bind_param(st_p->stmt, st_p->inbind))
    {
	sqd_fillca_stmt(st->ca, st_p->stmt);
	return -1;
    }
    return 0;
}

/*
**  execute non select statement
*/
DLLDECL void sqd_immediate(fgw_stmttype *st)
{
    fgw_mysqlstmttype *st_p;
    my_ulonglong rows;

    sqd_zeroca(st->ca);
    if (!st)
	return;
    else if (!(st_p=(fgw_mysqlstmttype *) st->sqlstmt))
	st->ca->sqlcode=RC_INSID;
    else if (st->curstate!=ST_EXECUTABLE)
	st->ca->sqlcode=RC_NEXEC;
    else if (!st_p->stmt)
	st->ca->sqlcode=RC_INSID;
    else
    {
	if (bind_params(st))
	    return;
	if (mysql_stmt_execute(st_p->stmt))
	{
	    sqd_fillca_stmt(st->ca, st_p->stmt);
	    return;
	}
	rows=mysql_stmt_affected_rows(st_p->stmt);
	st->ca->sqlerrd2=(rows==(my_ulonglong) -1)? 0: (int) rows;
    }
}

/*
**  grow truncated output buffers and refetch those columns
*/
static int refetch_truncated(fgw_stmttype *st)
{
    fgw_mysqlstmttype *st_p=(fgw_mysqlstmttype *) st->sqlstmt;
    int i, rebound=0;

    for (i=0; i<st_p->colcount; i++)
    {
	mysqlcol_t *c=&st_p->cols[i];
	MYSQL_BIND *b=&st_p->outbind[i];
	exprstack_t *e=&st_p->exprlist[i];

	if (!c->is_null && c->buf &&
	    (e->type==CSTRINGTYPE || e->type==FGWBYTETYPE ||
	     e->type==CDECIMALTYPE || e->type==CDATETYPE ||
	     e->type==CDTIMETYPE))
	{
	    size_t want=c->rlen+(e->type==FGWBYTETYPE? 0: 1);

	    if (want>MAXBLOBSIZE+1)
		want=MAXBLOBSIZE+1;
	    if (want>c->bufsize)
	    {
		if (alloc_colbuf(c, want))
		{
		    st->ca->sqlcode=RC_NOMEM;
		    return -1;
		}
		b->buffer=c->buf;
		b->buffer_length=(unsigned long) c->bufsize;
		if (e->type==CSTRINGTYPE || e->type==FGWBYTETYPE)
		    e->val.string=c->buf;
		if (mysql_stmt_fetch_column(st_p->stmt, b, (unsigned int) i, 0))
		{
		    sqd_fillca_stmt(st->ca, st_p->stmt);
		    return -1;
		}
		rebound=1;
	    }
	}
    }
    if (rebound && mysql_stmt_bind_result(st_p->stmt, st_p->outbind))
    {
	sqd_fillca_stmt(st->ca, st_p->stmt);
	return -1;
    }
    return 0;
}

/*
**  loads next row
*/
DLLDECL void sqd_nextrow(fgw_stmttype *st)
{
    fgw_mysqlstmttype *st_p;
    int i, r;

    if (!st)
	return;
    else if (!(st_p=(fgw_mysqlstmttype *) st->sqlstmt))
    {
	st->ca->sqlcode=RC_INSID;
	return;
    }
    else if (st->curstate<ST_DECLARED)
    {
	st->ca->sqlcode=RC_NDECL;
	return;
    }
    if (st->curstate==ST_DECLARED)
    {
	st->curstate=ST_NEWLYOPENED;
	sqd_zeroca(st->ca);
	if (bind_params(st))
	    return;
	if (mysql_stmt_execute(st_p->stmt))
	{
	    sqd_fillca_stmt(st->ca, st_p->stmt);
	    return;
	}
    }
    for (i=0; i<st_p->colcount; i++)
	st_p->cols[i].converted=0;
    r=mysql_stmt_fetch(st_p->stmt);
    if (r==0)
	st->curstate=ST_OPENED;
    else if (r==MYSQL_DATA_TRUNCATED)
    {
	if (!refetch_truncated(st))
	    st->curstate=ST_OPENED;
    }
    else if (r==MYSQL_NO_DATA)
	st->ca->sqlcode=RC_NOTFOUND;
    else
	sqd_fillca_stmt(st->ca, st_p->stmt);
}

/*
** returns next field in buffer
*/
DLLDECL exprstack_t *sqd_nexttoken(int field, fgw_stmttype *st_p)
{
    fgw_mysqlstmttype *m=(fgw_mysqlstmttype *) st_p->sqlstmt;
    exprstack_t *e;
    mysqlcol_t *col;
    size_t n;

    if (field>=m->colcount)
	return NULL;
    col=m->cols+field;
    e=m->exprlist+field;
    if (col->is_null)
	e->length=-1;
    else switch (e->type)
    {
      case FGWBYTETYPE:
	n=col->rlen;
	if (n>col->bufsize)
	    n=col->bufsize;
	e->length=(int) n;
	break;
      case CSTRINGTYPE:
	n=col->rlen;
	if (n>=col->bufsize)
	    n=col->bufsize-1;
	col->buf[n]='\0';
	e->length=0;
	break;
      case CDTIMETYPE:
	e->length=0;
	if (!col->converted)
	{
	    n=col->rlen;
	    if (n>=col->bufsize)
		n=col->bufsize-1;
	    col->buf[n]='\0';
	    if (col->sqltype==MYSQL_TYPE_TIME)
	    {
		e->val.datetime->dt_qual=TU_DTENCODE(TU_HOUR, TU_SECOND);
		IGNORE XSL_CALL(rxu_cvfmtdtime)(e, col->buf, "%H:%M:%S");
	    }
	    else if (n>20)
	    {
		e->val.datetime->dt_qual=TU_DTENCODE(TU_YEAR, TU_F5);
		IGNORE XSL_CALL(rxu_cvfmtdtime)(e, col->buf, "%Y-%m-%d %H:%M:%S.%F6");
	    }
	    else
	    {
		e->val.datetime->dt_qual=TU_DTENCODE(TU_YEAR, TU_SECOND);
		IGNORE XSL_CALL(rxu_cvfmtdtime)(e, col->buf, "%Y-%m-%d %H:%M:%S");
	    }
	    col->converted=1;
	}
	break;
      case CDATETYPE:
	e->length=0;
	if (!col->converted)
	{
	    n=col->rlen;
	    if (n>=col->bufsize)
		n=col->bufsize-1;
	    col->buf[n]='\0';
	    IGNORE XSL_CALL(rxu_cvfmtdate)(e, col->buf, "yyyy-mm-dd");
	    col->converted=1;
	}
	break;
      case CDECIMALTYPE:
	e->length=0;
	if (!col->converted)
	{
	    n=col->rlen;
	    if (n>=col->bufsize)
		n=col->bufsize-1;
	    col->buf[n]='\0';
	    IGNORE XSL_CALL(rxu_cvdecimal)(e, col->buf);
	    col->converted=1;
	}
	break;
      default:
	e->length=0;
	break;
    }
    return e;
}

/*
** returns field count
*/
DLLDECL int sqd_counttokens(fgw_stmttype *st_p)
{
    return ((fgw_mysqlstmttype *) st_p->sqlstmt)->colcount;
}

/*
** returns error message string
*/
DLLDECL void sqd_errmsg(int err, char *buf, int len)
{
    int l=(errbuflen>=len)? len-1: errbuflen;

    if (!buf || len<=0)
	return;
    if (l<0)
	l=0;
    if (err==sqlcode)
    {
	memcpy(buf, errbuf, l);
	buf[l]='\0';
    }
}

/*
** returns a description of the selected columns
*/
DLLDECL void sqd_describecol(fgw_stmttype *st_p, int column, exprstack_t *d)
{
    fgw_mysqlstmttype *m=(fgw_mysqlstmttype *) st_p->sqlstmt;
    mysqlcol_t *col;
    exprstack_t *el;

    if (column<0 || column>=m->colcount)
	memset(d, 0, sizeof(exprstack_t));
    else
    {
	col=m->cols+column;
	el=m->exprlist+column;
	d->type=el->type;
	switch (d->type)
	{
	  case CDECIMALTYPE:
	    d->length=(int) col->maxlen+1;
	    break;
	  default:
	    d->length=(int) col->maxlen;
	}
	d->val.string=col->colname;
    }
}
