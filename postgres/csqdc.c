/* Processed by ecpg (15.7) */
/* These include files are added by the preprocessor */
#include <ecpglib.h>
#include <ecpgerrno.h>
#include <sqlca.h>
/* Needed for informix compatibility */
#include <ecpg_informix.h>
/* End of automatic include section */

#line 1 "./csqdc.pgc"
/*
	CSQDC.pgc  -  SQSL interpreter PostgreSQL dynamic sql driver

	The 4glWorks application framework
	The Structured Query Scripting Language
	Copyright (C) 1992-2026 Marco Greco (marcogrecopriolo@gmail.com)

	Initial release: Nov 26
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

#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#if defined(MVS) || defined(_WIN32)
#include <winsock2.h>
#endif
#include <libpq-fe.h>
#include <pgtypes_date.h>
#include <pgtypes_interval.h>
#include <pgtypes_numeric.h>
#include <pgtypes_timestamp.h>
#include "cosdc.h"
#include "coslc.h"
#include "csqrc.h"
#include "crqxd.h"
#include "cxslc.h"

#ifdef FGW_VENDOR_CRT
#define FGW_CRT_STR2(x) #x
#define FGW_CRT_STR(x) FGW_CRT_STR2(x)
#define FGW_VENDOR_CRT_NAME FGW_CRT_STR(FGW_VENDOR_CRT)
#else
#define FGW_VENDOR_CRT_NAME NULL
#endif


#line 1 "/usr/include/pgsql/sqlda.h"
#ifndef ECPG_SQLDA_H
#define ECPG_SQLDA_H

#ifdef _ECPG_INFORMIX_H

#include "sqlda-compat.h"
typedef struct sqlvar_compat sqlvar_t;
typedef struct sqlda_compat sqlda_t;

#else

#include "sqlda-native.h"
typedef struct sqlvar_struct sqlvar_t;
typedef struct sqlda_struct sqlda_t;

#endif

#endif							/* ECPG_SQLDA_H */

#line 55 "./csqdc.pgc"


#define PG_BYTEA_OID 17
#define PG_DATE_OFFSET 36525	/* 2000-01-01 in SQSL's date representation */
#define PG_STMT_NAME_SIZE 32
#define PG_CONVERSION_SIZE 256

typedef struct
{
    short indicator;
    union
    {
	int integer;
	double real;
#ifndef USE_INFORMIX
	decimal number;
	timestamp datetime;
	interval span;
#endif
    } value;
    char *text;
} pg_param;

typedef struct
{
    exprstack_t value;
    union
    {
	fgw_dec_t number;
	fgw_dtime_t datetime;
	fgw_intrvl_t span;
    } converted;
    char *text;			/* value allocated by pgtypes, if any */
    unsigned char *bytes;	/* value allocated by libpq, if any */
} pg_column;

typedef struct
{
    char name[PG_STMT_NAME_SIZE];
    char *cursor_name;
    char *cursor_sql;
    sqlda_t *metadata;
    sqlda_t *row;
    sqlda_t input;
    pg_param *params;
    pg_column *columns;
} pg_statement;

static PGcancel *volatile active_cancel;
static char error_state[sizeof(sqlca.sqlstate) + 1];
static char error_message[sizeof(sqlca.sqlerrm.sqlerrmc) + 1];

XSL_STATE

static void pg_status(ca_t *ca)
{
    ca->sqlcode=sqlca.sqlcode;
    ca->sqlerrd1=sqlca.sqlerrd[1];
    ca->sqlerrd2=sqlca.sqlerrd[2]>INT_MAX? INT_MAX: (int) sqlca.sqlerrd[2];
    if (sqlca.sqlcode && sqlca.sqlcode!=RC_NOTFOUND)
    {
	memcpy(error_state, sqlca.sqlstate, sizeof(sqlca.sqlstate));
	snprintf(error_message, sizeof(error_message), "%.*s",
		 (int) sizeof(sqlca.sqlerrm.sqlerrmc), sqlca.sqlerrm.sqlerrmc);
    }
}

static char *pg_connection(fgw_stmttype *st)
{
    if (st->con && st->con->state)
	return st->con->cn_entry.char_id;
    st->ca->sqlcode=RC_INCON;
    return NULL;
}

static void pg_begin_call(char *connection)
{
    active_cancel=PQgetCancel(ECPGget_PGconn(connection));
}

static void pg_end_call(void)
{
    PGcancel *cancel=active_cancel;

    active_cancel=NULL;
    if (cancel)
	PQfreeCancel(cancel);
}

DLLDECL int sqd_init(XSL_PARMS)
{
    XSL_SETSTATE
    return SO_MASK|SO_SRCFLG|SO_TYPEABI;
}

DLLDECL void sqd_connect(char *host, char *as, char *user, char *passwd,
			 char *opt, ca_t *ca, char **private_area)
{
/* exec sql begin declare section */
     
       
     
     

#line 154 "./csqdc.pgc"
 char * target = host ;
 
#line 155 "./csqdc.pgc"
 char * connection = as ? as : host ;
 
#line 156 "./csqdc.pgc"
 char * username = user ;
 
#line 157 "./csqdc.pgc"
 char * password = passwd ;
/* exec sql end declare section */
#line 158 "./csqdc.pgc"


    *private_area=NULL;
    memset(ca, 0, sizeof(*ca));
    if (opt && opt[strspn(opt, " \t\r\n")])
	ca->sqlcode=RC_PSNTX;
    else if (!target || !connection || !*connection)
	ca->sqlcode=RC_INCON;
    else
    {
	const char *debug=getenv("SQSL_POSTGRES_CONNECT_DEBUG");
	int trace=debug && !strcmp(debug, "1");

	if (trace)
	    ECPGdebug(1, stderr);
	{ ECPGconnect(__LINE__, 1, target , username , password , connection, 1); }
#line 173 "./csqdc.pgc"

	if (trace)
	    ECPGdebug(0, stderr);
	pg_status(ca);
    }
}

DLLDECL void sqd_setconnection(char *host, char *name, ca_t *ca, char *private_area)
{
/* exec sql begin declare section */
     

#line 183 "./csqdc.pgc"
 char * connection = name ;
/* exec sql end declare section */
#line 184 "./csqdc.pgc"


    IGNORE host;
    /* SQSL statement-level callers pass only the first three arguments. */
    IGNORE sizeof(private_area);
    memset(ca, 0, sizeof(*ca));
    if (!connection)
	ca->sqlcode=RC_INCON;
    else
    {
	{ ECPGsetconn(__LINE__, connection);}
#line 194 "./csqdc.pgc"

	pg_status(ca);
    }
}

DLLDECL void sqd_disconnect(char *host, char *name, ca_t *ca, char *private_area)
{
/* exec sql begin declare section */
     

#line 202 "./csqdc.pgc"
 char * connection = name ;
/* exec sql end declare section */
#line 203 "./csqdc.pgc"

    PGconn *session;
    int socket_fd;

    IGNORE private_area;
    memset(ca, 0, sizeof(*ca));
    if (!connection || connection==(char *) -1)
    {
	ca->sqlcode=RC_INCON;
	return;
    }
    if (host==(char *) -1)
    {
	/* A forked child must not send Terminate on its parent's session. */
	session=ECPGget_PGconn(connection);
	if (!session)
	    return;
	socket_fd=PQsocket(session);
	if (socket_fd>=0)
	{
#if defined(MVS) || defined(_WIN32)
	    closesocket(socket_fd);
#else
	    close(socket_fd);
#endif
	}
    }
    { ECPGdisconnect(__LINE__, connection);}
#line 230 "./csqdc.pgc"

    pg_status(ca);
}

DLLDECL char *sqd_newstatement(void)
{
    return calloc(1, sizeof(pg_statement));
}

static void pg_clear_row(pg_statement *stmt)
{
    int i;
    sqlda_t *next;

    if (stmt->columns)
	for (i=0; i<stmt->metadata->sqld; i++)
	{
	    pg_column *column=stmt->columns+i;

	    if (column->text)
		free(column->text);
	    if (column->bytes)
		PQfreemem(column->bytes);
	    memset(column, 0, sizeof(*column));
	}
    while (stmt->row)
    {
	next=stmt->row->desc_next;
	XSL_CALL(fgw_vendorfree)(FGW_VENDOR_CRT_NAME, stmt->row);
	stmt->row=next;
    }
}

static void pg_clear_params(pg_statement *stmt)
{
    int i;

    for (i=0; i<stmt->input.sqld; i++)
	free(stmt->params[i].text);
    free(stmt->params);
    free(stmt->input.sqlvar);
    stmt->params=NULL;
    stmt->input.sqlvar=NULL;
    stmt->input.sqld=0;
}

DLLDECL void sqd_closestatement(fgw_stmttype *st)
{
    pg_statement *stmt=st->sqlstmt;
/* exec sql begin declare section */
     
     

#line 280 "./csqdc.pgc"
 char * connection ;
 
#line 281 "./csqdc.pgc"
 char * cursor ;
/* exec sql end declare section */
#line 282 "./csqdc.pgc"


    if (!stmt)
	return;
    pg_clear_row(stmt);
    if (st->curstate>=ST_NEWLYOPENED)
    {
	if (st->con && st->con->state)
	{
	    connection=st->con->cn_entry.char_id;
	    cursor=stmt->cursor_sql;
	    { ECPGdo(__LINE__, 1, 1, connection, 1, ECPGst_normal, "close $0", 
	ECPGt_char,&(cursor),(long)0,(long)1,(1)*sizeof(char), 
	ECPGt_NO_INDICATOR, NULL , 0L, 0L, 0L, ECPGt_EOIT, ECPGt_EORT);}
#line 293 "./csqdc.pgc"

	}
	st->curstate=ST_DECLARED;
    }
}

DLLDECL void sqd_freestatement(fgw_stmttype *st, int clean)
{
    pg_statement *stmt=st->sqlstmt;
/* exec sql begin declare section */
     
     

#line 303 "./csqdc.pgc"
 char * connection ;
 
#line 304 "./csqdc.pgc"
 char * prepared ;
/* exec sql end declare section */
#line 305 "./csqdc.pgc"


    if (!stmt)
	return;
    if (clean)
    {
	sqd_closestatement(st);
	if (stmt->name[0] && st->con && st->con->state)
	{
	    connection=st->con->cn_entry.char_id;
	    prepared=stmt->name;
	    { ECPGdeallocate(__LINE__, 1, connection, prepared);}
#line 316 "./csqdc.pgc"

	}
    }
    else
	pg_clear_row(stmt);
    pg_clear_params(stmt);
    if (stmt->cursor_sql)
	PQfreemem(stmt->cursor_sql);
    free(stmt->cursor_name);
    free(stmt->columns);
    XSL_CALL(fgw_vendorfree)(FGW_VENDOR_CRT_NAME, stmt->metadata);
    free(stmt);
    st->sqlstmt=NULL;
}

DLLDECL void sqd_setcursor(fgw_stmttype *st, char *name)
{
    pg_statement *stmt=st->sqlstmt;
    char *copy;

    if (!stmt || st->curstate>=ST_NEWLYOPENED)
    {
	st->ca->sqlcode=RC_INCUR;
	return;
    }
    copy=strdup(name);
    if (!copy)
    {
	st->ca->sqlcode=RC_NOMEM;
	return;
    }
    free(stmt->cursor_name);
    stmt->cursor_name=copy;
    if (stmt->cursor_sql)
    {
	PQfreemem(stmt->cursor_sql);
	stmt->cursor_sql=NULL;
    }
}

DLLDECL void sqd_prepare(fgw_stmttype *st, char *query)
{
    pg_statement *stmt=st->sqlstmt;
    sqlda_t *metadata=NULL;
/* exec sql begin declare section */
     
     
     

#line 361 "./csqdc.pgc"
 char * connection ;
 
#line 362 "./csqdc.pgc"
 char * prepared ;
 
#line 363 "./csqdc.pgc"
 char * sql = query ;
/* exec sql end declare section */
#line 364 "./csqdc.pgc"


    memset(st->ca, 0, sizeof(*st->ca));
    if (!stmt || st->curstate!=ST_UNINITIALIZED)
    {
	st->ca->sqlcode=RC_INSID;
	return;
    }
    if (!(connection=pg_connection(st)))
	return;
    snprintf(stmt->name, sizeof(stmt->name), "fgwps%d", st->st_entry.int_id);
    prepared=stmt->name;
    pg_begin_call(connection);
    { ECPGprepare(__LINE__, connection, 1, prepared, sql);}
#line 377 "./csqdc.pgc"

    pg_end_call();
    pg_status(st->ca);
    if (st->ca->sqlcode)
    {
	stmt->name[0]='\0';
	return;
    }
    pg_begin_call(connection);
    { ECPGdescribe(__LINE__, 1, 0, connection, prepared,
	ECPGt_sqlda, &metadata, 0L, 0L, 0L, 
	ECPGt_NO_INDICATOR, NULL , 0L, 0L, 0L, ECPGt_EORT);}
#line 386 "./csqdc.pgc"

    pg_end_call();
    pg_status(st->ca);
    stmt->metadata=metadata;
    if (st->ca->sqlcode)
	return;

    st->options&=~SO_INSCURS;	/* PostgreSQL executes each INSERT directly. */
    if (!metadata || !metadata->sqld)
    {
	st->curstate=ST_EXECUTABLE;
	return;
    }
    stmt->columns=calloc(metadata->sqld, sizeof(*stmt->columns));
    if (!stmt->columns)
    {
	st->ca->sqlcode=RC_NOMEM;
	return;
    }
    st->curstate=ST_DECLARED;
    st->options|=SO_STATICBUF;
}

DLLDECL void sqd_allocateda(fgw_stmttype *st, int entries)
{
    pg_statement *stmt=st->sqlstmt;

    st->ca->sqlcode=0;
    if (!stmt)
    {
	st->ca->sqlcode=RC_INSID;
	return;
    }
    pg_clear_params(stmt);
    if (entries<0 || entries>SHRT_MAX)
    {
	st->ca->sqlcode=RC_BTCNT;
	return;
    }
    if (!entries)
	return;
    stmt->input.sqlvar=calloc(entries, sizeof(*stmt->input.sqlvar));
    stmt->params=calloc(entries, sizeof(*stmt->params));
    if (!stmt->input.sqlvar || !stmt->params)
    {
	pg_clear_params(stmt);
	st->ca->sqlcode=RC_NOMEM;
	return;
    }
    stmt->input.sqld=entries;
}

DLLDECL void sqd_bindda(fgw_stmttype *st, int entry, int type, int size, char *value)
{
    static const char hex[]="0123456789abcdef";
    pg_statement *stmt=st->sqlstmt;
    pg_param *param;
    sqlvar_t *var;
    exprstack_t expr={0};
    char buffer[PG_CONVERSION_SIZE];
    const char *text=value;
    int i;

    if (!stmt || entry<0 || entry>=stmt->input.sqld)
    {
	st->ca->sqlcode=RC_BTCNT;
	return;
    }
    param=stmt->params+entry;
    var=stmt->input.sqlvar+entry;
    free(param->text);
    param->text=NULL;
    param->indicator=size<0? -1: 0;
    var->sqlind=&param->indicator;
    var->sqlitype=ECPGt_short;
    var->sqlilen=sizeof(param->indicator);
    var->sqltype=ECPGt_char;
    var->sqldata="";
    var->sqllen=1;
    if (size<0)
	return;
    switch (type)
    {
      case CINTTYPE:
	memcpy(&param->value.integer, value, sizeof(param->value.integer));
	var->sqltype=ECPGt_int;
	var->sqldata=(char *) &param->value.integer;
	var->sqllen=sizeof(param->value.integer);
	return;
      case CDOUBLETYPE:
	memcpy(&param->value.real, value, sizeof(param->value.real));
	var->sqltype=ECPGt_double;
	var->sqldata=(char *) &param->value.real;
	var->sqllen=sizeof(param->value.real);
	return;
      case CDATETYPE:
	expr.type=type;
	memcpy(&expr.val.intvalue, value, sizeof(expr.val.intvalue));
	text=XSL_CALL(rxu_topictstring)(&expr, buffer, sizeof(buffer),
				       "yyyy-mm-dd", CDATETYPE, 0);
	break;
#ifdef USE_INFORMIX
      case CDECIMALTYPE:
      case CMONEYTYPE:
      case CDTIMETYPE:
      case CINVTYPE:
	expr.type=type;
	expr.length=size;
	expr.val.string=value;
	text=XSL_CALL(rxu_tostring)(&expr, buffer, NULL);
	break;
#else
      case CDECIMALTYPE:
      case CMONEYTYPE:
	memcpy(&param->value.number, value, sizeof(param->value.number));
	var->sqltype=ECPGt_decimal;
	var->sqldata=(char *) &param->value.number;
	var->sqllen=sizeof(param->value.number);
	return;
      case CDTIMETYPE:
	param->value.datetime=((fgw_dtime_t *) value)->dt_usec;
	var->sqltype=ECPGt_timestamp;
	var->sqldata=(char *) &param->value.datetime;
	var->sqllen=sizeof(param->value.datetime);
	return;
      case CINVTYPE:
	param->value.span.time=((fgw_intrvl_t *) value)->in_usec;
	param->value.span.month=((fgw_intrvl_t *) value)->in_month;
	var->sqltype=ECPGt_interval;
	var->sqldata=(char *) &param->value.span;
	var->sqllen=sizeof(param->value.span);
	return;
#endif
      case FGWBYTETYPE:
	if (size>(INT_MAX-3)/2 || !(param->text=malloc((size_t) size*2+3)))
	{
	    st->ca->sqlcode=RC_NOMEM;
	    return;
	}
	param->text[0]='\\';
	param->text[1]='x';
	for (i=0; i<size; i++)
	{
	    unsigned char byte=value[i];

	    param->text[2+i*2]=hex[byte>>4];
	    param->text[3+i*2]=hex[byte&15];
	}
	param->text[2+size*2]='\0';
	break;
      case CSTRINGTYPE:
	break;
      default:
	st->ca->sqlcode=RC_NIMPL;
	return;
    }
    if (!param->text && !(param->text=strdup(text)))
    {
	st->ca->sqlcode=RC_NOMEM;
	return;
    }
    var->sqldata=param->text;
    var->sqllen=strlen(param->text)+1;
}

DLLDECL void sqd_immediate(fgw_stmttype *st)
{
    pg_statement *stmt=st->sqlstmt;
    sqlda_t *inputda;
/* exec sql begin declare section */
     
     

#line 556 "./csqdc.pgc"
 char * connection ;
 
#line 557 "./csqdc.pgc"
 char * prepared ;
/* exec sql end declare section */
#line 558 "./csqdc.pgc"


    memset(st->ca, 0, sizeof(*st->ca));
    if (!stmt || st->curstate!=ST_EXECUTABLE)
    {
	st->ca->sqlcode=stmt? RC_NEXEC: RC_INSID;
	return;
    }
    if (!(connection=pg_connection(st)))
	return;

    prepared=stmt->name;
    inputda=&stmt->input;
    pg_begin_call(connection);
    if (inputda->sqld)
	{ ECPGdo(__LINE__, 1, 1, connection, 1, ECPGst_execute, prepared, 
	ECPGt_sqlda, &inputda, 0L, 0L, 0L, 
	ECPGt_NO_INDICATOR, NULL , 0L, 0L, 0L, ECPGt_EOIT, ECPGt_EORT);}
#line 573 "./csqdc.pgc"

    else
	{ ECPGdo(__LINE__, 1, 1, connection, 1, ECPGst_execute, prepared, ECPGt_EOIT, ECPGt_EORT);}
#line 575 "./csqdc.pgc"

    pg_end_call();
    pg_status(st->ca);
    if (st->ca->sqlcode==RC_NOTFOUND)
	st->ca->sqlcode=0;
}

/*
** commit current batch for autocommit
*/
DLLDECL void sqd_autocommit(fgw_stmttype *st)
{
/* exec sql begin declare section */
     

#line 588 "./csqdc.pgc"
 char * connection ;
/* exec sql end declare section */
#line 589 "./csqdc.pgc"

    PGconn *session;

    memset(st->ca, 0, sizeof(*st->ca));
    if (!(connection=pg_connection(st)))
	return;
    session=ECPGget_PGconn(connection);
    if (!session || PQtransactionStatus(session)==PQTRANS_IDLE)
	return;
    pg_begin_call(connection);
    { ECPGtrans(__LINE__, connection, "commit");}
#line 599 "./csqdc.pgc"

    pg_end_call();
    pg_status(st->ca);
}

static int pg_open_cursor(fgw_stmttype *st, pg_statement *stmt, char *conn)
{
    char generated[PG_STMT_NAME_SIZE];
    char *name=stmt->cursor_name;
    PGconn *session=ECPGget_PGconn(conn);
    sqlda_t *inputda=&stmt->input;
/* exec sql begin declare section */
     
     
     
     

#line 611 "./csqdc.pgc"
 char * connection = conn ;
 
#line 612 "./csqdc.pgc"
 char * prepared = stmt -> name ;
 
#line 613 "./csqdc.pgc"
 char * cursor ;
 
#line 614 "./csqdc.pgc"
 char * hold_cursor ;
/* exec sql end declare section */
#line 615 "./csqdc.pgc"


    if (!session)
	return RC_INCON;
    if (!stmt->cursor_sql)
    {
	if (!name)
	{
	    snprintf(generated, sizeof(generated), "fgwpc%d", st->st_entry.int_id);
	    name=generated;
	}
	stmt->cursor_sql=PQescapeIdentifier(session, name, strlen(name));
	if (!stmt->cursor_sql)
	    return RC_NOMEM;
    }
    cursor=hold_cursor=stmt->cursor_sql;
    ECPGset_var( 0, &( cursor ), __LINE__);\
 /* declare $0 cursor for $1 */
#line 631 "./csqdc.pgc"

#line 631 "./csqdc.pgc"

    ECPGset_var( 1, &( hold_cursor ), __LINE__);\
 /* declare $0 cursor with hold for $1 */
#line 632 "./csqdc.pgc"

#line 632 "./csqdc.pgc"


    pg_begin_call(connection);
    if ((st->options & SO_WITHHOLD) || PQtransactionStatus(session)==PQTRANS_IDLE)
    {
	if (inputda->sqld)
	    { ECPGdo(__LINE__, 1, 1, connection, 1, ECPGst_normal, "declare $0 cursor with hold for $1", 
	ECPGt_char,&(hold_cursor),(long)0,(long)1,(1)*sizeof(char), 
	ECPGt_NO_INDICATOR, NULL , 0L, 0L, 0L, 
	ECPGt_char_variable,(ECPGprepared_statement(connection, prepared, __LINE__)),(long)1,(long)1,(1)*sizeof(char), 
	ECPGt_NO_INDICATOR, NULL , 0L, 0L, 0L, 
	ECPGt_sqlda, &inputda, 0L, 0L, 0L, 
	ECPGt_NO_INDICATOR, NULL , 0L, 0L, 0L, ECPGt_EOIT, ECPGt_EORT);}
#line 638 "./csqdc.pgc"

	else
	    { ECPGdo(__LINE__, 1, 1, connection, 1, ECPGst_normal, "declare $0 cursor with hold for $1", 
	ECPGt_char,&(hold_cursor),(long)0,(long)1,(1)*sizeof(char), 
	ECPGt_NO_INDICATOR, NULL , 0L, 0L, 0L, 
	ECPGt_char_variable,(ECPGprepared_statement(connection, prepared, __LINE__)),(long)1,(long)1,(1)*sizeof(char), 
	ECPGt_NO_INDICATOR, NULL , 0L, 0L, 0L, ECPGt_EOIT, ECPGt_EORT);}
#line 640 "./csqdc.pgc"

    }
    else
    {
	if (inputda->sqld)
	    { ECPGdo(__LINE__, 1, 1, connection, 1, ECPGst_normal, "declare $0 cursor for $1", 
	ECPGt_char,&(cursor),(long)0,(long)1,(1)*sizeof(char), 
	ECPGt_NO_INDICATOR, NULL , 0L, 0L, 0L, 
	ECPGt_char_variable,(ECPGprepared_statement(connection, prepared, __LINE__)),(long)1,(long)1,(1)*sizeof(char), 
	ECPGt_NO_INDICATOR, NULL , 0L, 0L, 0L, 
	ECPGt_sqlda, &inputda, 0L, 0L, 0L, 
	ECPGt_NO_INDICATOR, NULL , 0L, 0L, 0L, ECPGt_EOIT, ECPGt_EORT);}
#line 645 "./csqdc.pgc"

	else
	    { ECPGdo(__LINE__, 1, 1, connection, 1, ECPGst_normal, "declare $0 cursor for $1", 
	ECPGt_char,&(cursor),(long)0,(long)1,(1)*sizeof(char), 
	ECPGt_NO_INDICATOR, NULL , 0L, 0L, 0L, 
	ECPGt_char_variable,(ECPGprepared_statement(connection, prepared, __LINE__)),(long)1,(long)1,(1)*sizeof(char), 
	ECPGt_NO_INDICATOR, NULL , 0L, 0L, 0L, ECPGt_EOIT, ECPGt_EORT);}
#line 647 "./csqdc.pgc"

    }
    pg_end_call();
    pg_status(st->ca);
    return st->ca->sqlcode;
}

DLLDECL void sqd_nextrow(fgw_stmttype *st)
{
    pg_statement *stmt=st->sqlstmt;
    sqlda_t *rowda=NULL;
/* exec sql begin declare section */
     
     

#line 659 "./csqdc.pgc"
 char * connection ;
 
#line 660 "./csqdc.pgc"
 char * cursor ;
/* exec sql end declare section */
#line 661 "./csqdc.pgc"


    memset(st->ca, 0, sizeof(*st->ca));
    if (!stmt || st->curstate<ST_DECLARED)
    {
	st->ca->sqlcode=stmt? RC_NDECL: RC_INSID;
	return;
    }
    if (!(connection=pg_connection(st)))
	return;
    pg_clear_row(stmt);
    if (st->curstate==ST_DECLARED)
    {
	if ((st->ca->sqlcode=pg_open_cursor(st, stmt, connection)))
	    return;
	st->curstate=ST_NEWLYOPENED;
    }

    cursor=stmt->cursor_sql;
    pg_begin_call(connection);
    { ECPGdo(__LINE__, 1, 1, connection, 1, ECPGst_normal, "fetch $0", 
	ECPGt_char,&(cursor),(long)0,(long)1,(1)*sizeof(char), 
	ECPGt_NO_INDICATOR, NULL , 0L, 0L, 0L, ECPGt_EOIT, 
	ECPGt_sqlda, &rowda, 0L, 0L, 0L, 
	ECPGt_NO_INDICATOR, NULL , 0L, 0L, 0L, ECPGt_EORT);}
#line 681 "./csqdc.pgc"

    pg_end_call();
    pg_status(st->ca);
    stmt->row=rowda;
    if (!st->ca->sqlcode)
    {
	if (!rowda)
	    st->ca->sqlcode=RC_NOTFOUND;
	else
	    st->curstate=ST_OPENED;
    }
}

static int pg_column_type(sqlvar_t *var)
{
    if (var->sqlxid==PG_BYTEA_OID)
	return FGWBYTETYPE;
    switch (var->sqltype)
    {
      case ECPGt_short:
      case ECPGt_int:
      case ECPGt_bool:
	return CINTTYPE;
      case ECPGt_float:
      case ECPGt_double:
	return CDOUBLETYPE;
      case ECPGt_date:
	return CDATETYPE;
      case ECPGt_decimal:
	return CDECIMALTYPE;
      case ECPGt_timestamp:
	return CDTIMETYPE;
      case ECPGt_interval:
	return CINVTYPE;
      default:
	return CSTRINGTYPE;
    }
}

#ifndef USE_INFORMIX
/* ECPG SQLDA hands out its fixed-width decimal by value. */
typedef char pg_decimal_layout[
    sizeof(fgw_dec_t)==sizeof(decimal) &&
    offsetof(fgw_dec_t, digits)==offsetof(decimal, digits)? 1: -1];
#endif

static int pg_convert_column(pg_column *column, sqlvar_t *var)
{
    exprstack_t *e=&column->value;
    fgw_intrvl_t *span=&column->converted.span;
    interval *source;
    int rc=0;
#ifdef USE_INFORMIX
    numeric *number;
    char *text;
    char buffer[PG_CONVERSION_SIZE];
    long long days, hours, minutes, seconds, fraction, magnitude;
    int negative;
#endif

    switch (e->type)
    {
      case CDECIMALTYPE:
	e->val.decimal=&column->converted.number;
#ifdef USE_INFORMIX
	number=PGTYPESnumeric_new();
	if (!number)
	    return RC_NOMEM;
	text=NULL;
	if (!PGTYPESnumeric_from_decimal((decimal *) var->sqldata, number))
	    text=PGTYPESnumeric_to_asc(number, -1);
	PGTYPESnumeric_free(number);
	if (!text)
	    return RC_ERANG;
	rc=XSL_CALL(rxu_cvdecimal)(e, text);
	PGTYPESchar_free(text);
#else
	memcpy(e->val.decimal, var->sqldata, sizeof(*e->val.decimal));
#endif
	if (!rc)
	    e->length=(XSL_CALL(rxu_decgetprec)(e->val.decimal)<<8)|
		      XSL_CALL(rxu_decgetscale)(e->val.decimal);
	break;
      case CDTIMETYPE:
	e->val.datetime=&column->converted.datetime;
	e->val.datetime->dt_qual=TU_DTENCODE(TU_YEAR, TU_F5);
#ifdef USE_INFORMIX
	text=PGTYPEStimestamp_to_asc(*(timestamp *) var->sqldata);
	if (!text)
	    return RC_ERANG;
	if (strlen(text)==19)
	    e->val.datetime->dt_qual=TU_DTENCODE(TU_YEAR, TU_SECOND);
	else if (strlen(text)==26 && text[19]=='.')
	    text[25]='\0';
	rc=XSL_CALL(rxu_cvfmtdtime)(e, text, NULL);
	PGTYPESchar_free(text);
#else
	e->val.datetime->dt_usec=*(timestamp *) var->sqldata;
#endif
	e->length=e->val.datetime->dt_qual;
	break;
      case CINVTYPE:
	source=(interval *) var->sqldata;
	e->val.interval=span;
	span->in_qual=source->month && !source->time? TU_IENCODE(9, TU_YEAR, TU_MONTH):
						     TU_IENCODE(9, TU_DAY, TU_F5);
#ifdef USE_INFORMIX
	if (source->month && source->time)
	    return RC_IDTIV;
	if (source->month)
	{
	    if (source->month==LONG_MIN)
		return RC_ERANG;
	    magnitude=source->month<0? -source->month: source->month;
	    snprintf(buffer, sizeof(buffer), "%s%lld-%02lld",
		     source->month<0? "-": "", magnitude/12, magnitude%12);
	}
	else
	{
	    negative=source->time<0;
	    magnitude=source->time/10;
	    if (negative)
		magnitude=-magnitude;
	    fraction=magnitude%100000;
	    seconds=magnitude/100000;
	    minutes=seconds/60;
	    hours=minutes/60;
	    days=hours/24;
	    snprintf(buffer, sizeof(buffer), "%s%lld %02lld:%02lld:%02lld.%05lld",
		     negative? "-": "", days, hours%24, minutes%60, seconds%60, fraction);
	}
	rc=XSL_CALL(rxu_cvfmtinv)(e, buffer, NULL);
#else
	span->in_usec=source->time;
	span->in_month=source->month;
#endif
	e->length=span->in_qual;
    }
    return rc;
}

DLLDECL exprstack_t *sqd_nexttoken(int field, fgw_stmttype *st)
{
    pg_statement *stmt=st->sqlstmt;
    sqlvar_t *var;
    pg_column *column;
    exprstack_t *expr;
    size_t length;
    int rc;
    size_t capacity=64;

    if (!stmt || !stmt->row || field<0 ||
	field>=stmt->row->sqld || field>=stmt->metadata->sqld)
	return NULL;
    var=stmt->row->sqlvar+field;
    column=stmt->columns+field;
    expr=&column->value;
    if (expr->type)
	return expr;

    expr->type=pg_column_type(var);
    if (*var->sqlind<0)
    {
	expr->length=-1;
	expr->val.string="";
	return expr;
    }
    if (expr->type==FGWBYTETYPE)
    {
	column->bytes=PQunescapeBytea((unsigned char *) var->sqldata, &length);
	if (column->bytes)
	{
	    expr->val.string=(char *) column->bytes;
	    expr->length=length;
	    return expr;
	}
	goto nomem;
    }
    switch (var->sqltype)
    {
      case ECPGt_short:
	expr->val.intvalue=*(short *) var->sqldata;
	break;
      case ECPGt_int:
	expr->val.intvalue=*(int *) var->sqldata;
	break;
      case ECPGt_bool:
	expr->val.intvalue=*(bool *) var->sqldata;
	break;
      case ECPGt_float:
	expr->val.real=*(float *) var->sqldata;
	break;
      case ECPGt_double:
	expr->val.real=*(double *) var->sqldata;
	break;
      case ECPGt_date:
	expr->val.intvalue=*(date *) var->sqldata+PG_DATE_OFFSET;
	break;
      case ECPGt_long:
      case ECPGt_long_long:
	column->text=malloc(capacity);
	if (column->text)
	{
	    if (var->sqltype==ECPGt_long)
		snprintf(column->text, capacity, "%ld", *(long *) var->sqldata);
	    else
		snprintf(column->text, capacity, "%lld", *(long long *) var->sqldata);
	}
	break;
      case ECPGt_timestamp:
	if (*(timestamp *) var->sqldata==INT64_MIN ||
	    *(timestamp *) var->sqldata==INT64_MAX)
	{
	    char *text=PGTYPEStimestamp_to_asc(*(timestamp *) var->sqldata);

	    if (!text)
		goto nomem;
	    column->text=strdup(text);
	    PGTYPESchar_free(text);
	    if (!column->text)
		goto nomem;
	    expr->type=CSTRINGTYPE;
	    expr->val.string=column->text;
	    expr->length=strlen(column->text);
	    return expr;
	}
	/* fall through */
      case ECPGt_decimal:
      case ECPGt_interval:
	if ((rc=pg_convert_column(column, var)))
	{
	    st->ca->sqlcode=rc;
	    expr->length=-1;
	    expr->val.string="";
	}
	return expr;
      default:
	expr->val.string=var->sqldata;
	expr->length=strlen(var->sqldata);
	return expr;
    }
    switch (expr->type)
    {
      case CINTTYPE:
	expr->length=sizeof(int);
	break;
      case CDOUBLETYPE:
	expr->length=sizeof(double);
	break;
      case CDATETYPE:
	expr->length=10;
	break;
      default:
	if (!column->text)
	    goto nomem;
	expr->val.string=column->text;
	expr->length=strlen(column->text);
    }
    return expr;

nomem:
    st->ca->sqlcode=RC_NOMEM;
    expr->length=-1;
    expr->val.string="";
    return expr;
}

DLLDECL int sqd_counttokens(fgw_stmttype *st)
{
    pg_statement *stmt=st->sqlstmt;

    return (stmt && stmt->metadata)? stmt->metadata->sqld: 0;
}

DLLDECL void sqd_describecol(fgw_stmttype *st, int field, exprstack_t *desc)
{
    pg_statement *stmt=st->sqlstmt;
    sqlvar_t *var;

    memset(desc, 0, sizeof(*desc));
    if (field<0 || field>=sqd_counttokens(st))
	return;
    var=stmt->metadata->sqlvar+field;
    desc->type=pg_column_type(var);
    desc->val.string=var->sqlname;
    switch (desc->type)
    {
      case CINTTYPE:
	desc->length=11;
	break;
      case CDOUBLETYPE:
	desc->length=24;
	break;
      case CDATETYPE:
	desc->length=10;
	break;
      case CDECIMALTYPE:
	desc->length=(30<<8)|10;
	break;
      case CDTIMETYPE:
	desc->length=25;
	break;
      case CINVTYPE:
	desc->length=24;
	break;
      default:
	desc->length=var->sqltypelen>0? var->sqltypelen: 0;
    }
}

DLLDECL void sqd_errmsg(int err, char *buf, int len)
{
    if (len>0)
	snprintf(buf, len, "%d %s %s", err, error_state, error_message);
}

DLLDECL void sqd_break(void)
{
    PGcancel *cancel=active_cancel;
    char error[256];

    if (cancel)
	PQcancel(cancel, error, sizeof(error));
}
