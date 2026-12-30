/*
        CRXXC.c  -  Expression stack runtime execution: allocation and runner

        The 4glWorks application framework
        The Structured Query Scripting Language
        Copyright (C) 1992-2026 Marco Greco (marcogrecopriolo@gmail.com)

        Initial release: May 00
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

#include <string.h>
#include "coslc.h"
#include "chstc.h"
#include "csqpc.h"
#include "csqrc.h"
#include "crqxd.h"
#include "crqxp.h"
#include "crxoc.h"
#include "crxxd.h"

extern TGLOB parserstate_t *pstate;

#define TAPEBLOCK	64

/*
** true if pstate->pcode has runnable code
*/
int rxx_runnable()
{
     return (pstate->pcode.curbuf && pstate->pcode.parsecnt<TAPEBLOCK);
}

/*
** allocate new node
*/
instruction_t *rxx_newinstr(parserstate_t *state)
{
    instruction_t *next, *last;
    
    if (state->pcode.parsecnt>1)
	next=state->pcode.curbuf+TAPEBLOCK-((state->pcode.parsecnt)--);
    else
    {
	if (!(next=(instruction_t *) fgw_tssmalloc(&state->pcode.pcodehead,
					   TAPEBLOCK*sizeof(instruction_t))))
	    return NULL;
	if (state->pcode.curbuf)
	{
	    last=state->pcode.curbuf+TAPEBLOCK-((state->pcode.parsecnt)--);
	    memset(last, 0 , sizeof(instruction_t));
	    last->func=rxo_jump;
	    last->skip_to=next;
	}
	state->pcode.curbuf=next;
	state->pcode.parsecnt=TAPEBLOCK-1;
	if (!pstate->pcode.entry)
	    pstate->pcode.entry=next;
    }
    memset(next, 0 , sizeof(instruction_t));
    return next;
}

/*
** returns last pcode entry as a jump address
*/
instruction_t *rxx_setjump(parserstate_t *state)
{
    if (state->pcode.parsecnt>0)
	return state->pcode.curbuf+TAPEBLOCK-((state->pcode.parsecnt));
    else
	return NULL;
}

/*
** leave one empty pcode block
*/
void rxx_emptypcode(parserstate_t *state)
{
    fgw_tsstype *next;

    if (state->pcode.pcodehead)
    {
	if (next=state->pcode.pcodehead->next)	/* being naughty here.... */
	    fgw_tssdrop(&next);
	state->pcode.curbuf=(instruction_t *) &(state->pcode.pcodehead->string);
	state->pcode.pcodehead->next=NULL;
	state->pcode.parsecnt=TAPEBLOCK;
	state->pcode.entry=state->pcode.curbuf;
	fgw_tssdrop(&state->pcode.parsehead);
    }
}

/*
** latch or unlatch hash entries referenced by pcode
*/
void rxx_latchpcode(pcode_t *pcode, int op)
{
    fgw_tsstype *b;
    int savestatus=status;

    if (!pcode || !pcode->pcodehead || !pcode->curbuf ||
	!pstate || !pstate->vars || !op)
	return;
    if (op>0)
    {
	int latched=0;

	if (pcode->flags & PC_LATCHED)
	    return;
	for (b=pcode->pcodehead; b; b=b->next)
	{
	    instruction_t *i=(instruction_t *) &(b->string);
	    instruction_t *end=(i==pcode->curbuf)?
			       pcode->curbuf+TAPEBLOCK-pcode->parsecnt:
			       i+TAPEBLOCK;

	    for (; i<end; i++)
		if (i->constant.type==FGWIDTYPE && i->constant.val.identifier &&
		    !(i->flags & RT_LATCHED))
		{
		    status=0;
		    fgw_hstlatch(pstate->vars, i->constant.val.identifier, 1);
		    if (!status)
		    {
			i->flags|=RT_LATCHED;
			latched=1;
		    }
		}
	}
	if (latched)
	    pcode->flags|=PC_LATCHED;
    }
    else
    {
	if (!(pcode->flags & PC_LATCHED))
	    return;
	for (b=pcode->pcodehead; b; b=b->next)
	{
	    instruction_t *i=(instruction_t *) &(b->string);
	    instruction_t *end=(i==pcode->curbuf)?
			       pcode->curbuf+TAPEBLOCK-pcode->parsecnt:
			       i+TAPEBLOCK;

	    for (; i<end; i++)
		if (i->constant.type==FGWIDTYPE && i->constant.val.identifier &&
		    (i->flags & RT_LATCHED))
		{
		    fgw_hstlatch(pstate->vars, i->constant.val.identifier, -1);
		    i->flags&=~RT_LATCHED;
		}
	}
	pcode->flags&=~PC_LATCHED;
    }
    status=savestatus;
}

/*
** frees pcode blocks
*/
void rxx_droppcode(pcode_t *pcode)
{
    if (pcode && pcode->pcodehead)
    {
	if (pcode->flags & PC_LATCHED)
	    rxx_latchpcode(pcode, -1);
	fgw_tssdrop(&pcode->parsehead);
	fgw_tssdrop(&pcode->pcodehead);
	memset(pcode, 0, sizeof(pcode_t));
    }
}

/*
** swaps two pcodes
*/
void rxx_swappcode(pcode_t *s1, pcode_t *s2)
{
    pcode_t d;

    fgw_move(&d, s1, sizeof(d));
    fgw_move(s1, s2, sizeof(d));
    fgw_move(s2, &d, sizeof(d));
}

/*
** execute pcode
**
** FIXME: here's a whole collections of hacks (pcode, stack, exphead, stmt)
*/
int rxx_execute(pcode_t *pcode, fgw_stmttype *stmt)
{
    int rc;
    fgw_stacktype *stack;
    instruction_t *last, *saveinstrp=pstate->instrp;
    fgw_tsstype *saveexphead=pstate->exphead;

    if (stmt)
    {
	stack=&stmt->stack;
	pstate->exphead=stmt->usinghead;
	pstate->runneroptions|=RT_CONSTOPT;
    }
    else
	stack=&pstate->exprlist;
    if (pcode)
    {
	pstate->instrp=pcode->entry;
	last=pcode->curbuf+TAPEBLOCK-pcode->parsecnt;
    }
    else
    {
	if (!pstate->instrp)
	     pstate->instrp=pstate->pcode.entry;
	last=pstate->pcode.curbuf+TAPEBLOCK-pstate->pcode.parsecnt;
    }
    while (pstate->instrp!=last)
    {
	if (rc=pstate->instrp->func(stack))
	{
	    rc=rqx_rc(rc, pstate->instrp->src_id);
	    if (RC_ERRSKIP(rc))
		pstate->ca.sqlcode=rc;
	    if (pcode)
		pstate->instrp=saveinstrp;
	    if (stmt)
	    {
		stmt->usinghead=pstate->exphead;
		pstate->exphead=saveexphead;
	    }
	    pstate->runneroptions&=~RT_CONSTOPT;
	    return rc;
	}
	else if (pstate->instrp->src_id)
	    pstate->ca.sqlcode=0;
	pstate->instrp++;
    }
    if (pcode)
	pstate->instrp=saveinstrp;
    if (stmt)
    {
	stmt->usinghead=pstate->exphead;
	pstate->exphead=saveexphead;
    }
    pstate->runneroptions&=~RT_CONSTOPT;
    return 0;
}
