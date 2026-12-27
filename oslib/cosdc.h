/*
	COSDC.h  -  OS dependent definitions

	The 4glWorks application framework
	The Structured Query Scripting Language
	Copyright (C) 1992-2026 Marco Greco (marcogrecopriolo@gmail.com)

	Initial release: Jun 09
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

#ifndef COSDC_H

/*
** Microsoft Visual Studio
*/
#ifdef MVS
#include <windows.h>
#define DLLDECL __declspec(dllexport)

/* hack alert! no unistd.h - trick XSL into compiling */
#define pid_t int
#undef ssize_t
typedef SSIZE_T ssize_t;
/*
** everything else
*/
#else
#define DLLDECL
#include "unistd.h"
#endif
#include "sys/types.h"

/*
** for old time's sake
*/
#undef near				/* windows.h defines near empty */
#undef IGNORE				/* some MinGW have it, I should move to FGW_IGNORE */
#if defined(__STDC__) || defined(MVS)	/* MSVC supports ANSI C even when __STDC__ is undefined. */
#define IGNORE (void)
#else
#define IGNORE
#define void int
#define unsigned
#endif

#define COSDC_H
#endif
