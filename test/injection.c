/*
	injection.c  -  C test for K_injection / PF_INJECTION / RC_EXPINJ

	The Structured Query Scripting Language
	Copyright (C) 1992-2026 Marco Greco (marcogrecopriolo@gmail.com)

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

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "coslc.h"
#include "cfioc.h"
#include "csqpc.h"
#include "csqrc.h"

/* host callbacks required by libsqsl */
void sqsl_getmessage(int e, char *b, int l)
{
    snprintf(b, (size_t) l, "%i?", e);
}

void sqsl_numrows(int rows, execinfo_t *execinfo)
{
}

int sqsl_asktouch(int touch, execinfo_t *execinfo)
{
    return 0;
}

int sqsl_promptpasswd(int tok, int opts, char *txt,
		      char *e_buf, int *len, int verbose, execinfo_t *execinfo)
{
    return RC_NIMPL;
}

int sqsl_picklist(int tok, int opts, char *txt, char *e_buf,
		  int *len, char *sep, char *quotes, int verbose, execinfo_t *execinfo)
{
    return RC_NIMPL;
}

static int run_query(const char *query, int flags)
{
    execinfo_t execinfo;
    fgw_loc_t vars, txtvar;
    int rc;

    memset(&execinfo, 0, sizeof(execinfo));
    memset(&vars, 0, sizeof(vars));
    memset(&txtvar, 0, sizeof(txtvar));
    vars.loc_loctype=LOCMEMORY;
    vars.loc_indicator=-1;
    txtvar.loc_loctype=LOCMEMORY;
    txtvar.loc_indicator=-1;

    rc=fgw_sqlexec((char *) query, (int) strlen(query), 0, flags,
		   WIDTH_NOWRAP, &vars, &txtvar, &execinfo);
    fgw_sqlrelease(&vars);
    return rc;
}

int main(void)
{
    FILE *fp;
    int rc;
    const char *exp_query="let a = <+ read injection-inc.res +>;";
    const char *lit_query="display \"a;b\";";

    fp=fopen("injection-inc.res", "w");
    if (!fp)
    {
	perror("injection-inc.res");
	return 1;
    }
    fputs("1; display 99;\n", fp);
    fclose(fp);

    /* without K_injection, ';' from expansion is allowed */
    rc=run_query(exp_query, K_isbatch);
    if (rc!=0)
    {
	fprintf(stderr, "expected 0 without K_injection, got 0x%x\n",
		(unsigned) rc);
	return 1;
    }

    /* with K_injection, ';' from expansion must return RC_EXPINJ */
    rc=run_query(exp_query, K_isbatch|K_injection);
    if (rc!=(int) RC_EXPINJ)
    {
	fprintf(stderr, "expected RC_EXPINJ (0x%x) with K_injection, got 0x%x\n",
		(unsigned) RC_EXPINJ, (unsigned) rc);
	return 1;
    }

    /* with K_injection, literal ';' inside quotes is still allowed */
    rc=run_query(lit_query, K_isbatch|K_injection);
    if (rc!=0)
    {
	fprintf(stderr, "expected 0 for quoted ';' with K_injection, got 0x%x\n",
		(unsigned) rc);
	return 1;
    }

    return 0;
}
