/*
	testext.c  -  dummy SQSL extractor module for tests

	The Structured Query Scripting Language
	Copyright (C) 1992-2026 Marco Greco (marcogrecopriolo@gmail.com)

        Initial release: Dec 66
        Current release: Dec 66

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
#include <stdlib.h>
#include <string.h>
#include "cosdc.h"
#include "csqrc.h"
#include "crxuc.h"
#include "crqxd.h"
#include "cxslc.h"

XSL_STATE

/*
**  initialize shared object
*/
DLLDECL int sqd_init(XSL_PARMS)
{
    XSL_SETSTATE
    return SO_MASK|SO_EXTFLG|SO_ABIANY;
}

/*
**  dummy extractor: splits '|' delimited fields per line (rows separated by '\n')
**  returns CINTTYPE for short all-digit fields, CSTRINGTYPE otherwise
*/
DLLDECL int extract(char *source, int *currfield, exprstack_t *expr, fgw_tsstype **tss)
{
    int start=*currfield;
    int pos, len, isint;
    char *s;

    if (!source)
	return RC_NOTFOUND;
    if (source[start]=='\r' && source[start+1]=='\n')
    {
	*currfield=start+2;
	return RC_NOTFOUND;
    }
    if (source[start]=='\n')
    {
	*currfield=start+1;
	return RC_NOTFOUND;
    }
    if (source[start]=='\0')
	return RC_NOTFOUND;

    pos=start;
    isint=1;
    while (source[pos] && source[pos]!='|' &&
	   source[pos]!='\n' && source[pos]!='\r')
    {
	if (!isdigit((unsigned char) source[pos]))
	    isint=0;
	pos++;
    }
    len=pos-start;
    if (source[pos]=='|')
	*currfield=pos+1;
    else
	*currfield=pos;

    if (len>0 && len<10 && isint)
    {
	int i, v=0;

	for (i=start; i<pos; i++)
	    v=v*10+(source[i]-'0');
	expr->type=CINTTYPE;
	expr->val.intvalue=v;
	return 0;
    }

    if (!(s=XSL_CALL(rxu_malloc)(len+1)))
	return RC_NOMEM;
    if (len>0)
	memcpy(s, source+start, len);
    s[len]='\0';
    expr->type=CSTRINGTYPE;
    expr->val.string=s;
    return 0;
}

DLLDECL void sqd_errmsg(int err, char *buf, int len)
{
    /* no ad hoc errors */
}
