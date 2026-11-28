/*
	DB2SRC.h  -  db2 dynamic sql driver statement defines

	The 4glWorks application framework
	The Structured Query Scripting Language
	Copyright (C) 1992-2020 Marco Greco (marcogrecopriolo@gmail.com)

	Initial release: Mar 03
	Current release: Jun 20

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

#define FGW_EXCLUSIVE 1

#define FGW_COMMIT 1
#define FGW_ROLLBACK 2

#define FGW_UR 10
#define FGW_CS 11
#define FGW_RR 12
#define FGW_RS 13

int db2api_parser(char *buffer, int mode, int *sc);
