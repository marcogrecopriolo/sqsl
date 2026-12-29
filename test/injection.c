/*
	injection.c  -  C test for PF_INJECTION / RC_EXPINJ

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
	Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307 USA
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "coslc.h"
#include "cascc.h"
#include "cfioc.h"
#include "chstc.h"
#include "csqpc.h"
#include "csqrc.h"
#include "crqfc.h"
#include "crqxp.h"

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
    parserstate_t state;
    execinfo_t execinfo;
    fgw_loc_t vars, txtvar;
    int rc;

    memset(&state, 0, sizeof(state));
    memset(&execinfo, 0, sizeof(execinfo));
    memset(&vars, 0, sizeof(vars));
    memset(&txtvar, 0, sizeof(txtvar));
    vars.loc_loctype=LOCMEMORY;
    vars.loc_indicator=-1;
    txtvar.loc_loctype=LOCMEMORY;
    txtvar.loc_indicator=-1;

    state.execinfo=&execinfo;
    state.errorinfo=&execinfo.errorinfo;
    state.i_query=(char *) query;
    state.i_size=(int) strlen(query);
    state.vars=&vars;
    state.flags=flags;
    state.expstate=ES_SILENT;
    state.def_fd=FD_TOBLOB;
    state.curr_fd=state.def_fd;
    state.txtvar=&txtvar;

    if ((rc=rqx_init(&state, 0)))
	return rc;
    fgw_locatehash(&vars, 32);
    fgw_locatetext(state.txtvar);
    rqf_openfile(state.txtvar, state.curr_fd);
    fgw_stackinit(&state.exprlist, sizeof(exprstack_t));
    fgw_stackinit(&state.control, sizeof(controlstack_t));
    sql_parserinit(&state);
    rc=sql_execcmd(&state);
    fgw_stackfree(&state.control, NULL);
    fgw_stackfree(&state.exprlist, NULL);
    fgw_tssdrop(&state.exphead);
    fgw_freetext(&txtvar);
    sql_parserfree(&state);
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

    /* without PF_INJECTION, ';' from expansion is allowed */
    rc=run_query(exp_query, 0);
    if (rc!=0)
    {
	fprintf(stderr, "expected 0 without PF_INJECTION, got 0x%x\n",
		(unsigned) rc);
	return 1;
    }

    /* with PF_INJECTION, ';' from expansion must return RC_EXPINJ */
    rc=run_query(exp_query, PF_INJECTION);
    if (rc!=(int) RC_EXPINJ)
    {
	fprintf(stderr, "expected RC_EXPINJ (0x%x) with PF_INJECTION, got 0x%x\n",
		(unsigned) RC_EXPINJ, (unsigned) rc);
	return 1;
    }

    /* with PF_INJECTION, literal ';' inside quotes is still allowed */
    rc=run_query(lit_query, PF_INJECTION);
    if (rc!=0)
    {
	fprintf(stderr, "expected 0 for quoted ';' with PF_INJECTION, got 0x%x\n",
		(unsigned) rc);
	return 1;
    }

    return 0;
}
