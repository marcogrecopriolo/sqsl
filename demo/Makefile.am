#	MAKEFILE.am - Demos
#
#	The Structured Query Scripting Language
#	Copyright (C) 1992-2026 Marco Greco (marcogrecopriolo@gmail.com)
#
#	Initial release: Apr 08
#	Current release: Dec 26
#
#	This library is free software; you can redistribute it and/or
#	modify it under the terms of the GNU Lesser General Public
#	License as published by the Free Software Foundation; either
#	version 2.1 of the License, or (at your option) any later version.
#
#	This library is distributed in the hope that it will be useful,
#	but WITHOUT ANY WARRANTY; without even the implied warranty of
#	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
#	Lesser General Public License for more details.
#
#	You should have received a copy of the GNU Lesser General Public
#	License along with this library; if not, write to the Free Software
#	Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA

demodir = $(exec_prefix)/demo
informixdemodir = $(demodir)/informix
postgresdemodir = $(demodir)/postgres

dist_demo_DATA = workload1.sqsl workload2.sqsl migrate.sqsl \
		 httpd.sqsl ipcagg.sqsl logreport.sqsl

dist_informixdemo_DATA = informix/database.sqsl informix/columns.sqsl \
			 informix/indexes.sqsl informix/users.sqsl \
			 informix/tables.sqsl informix/dostats.sqsl

dist_postgresdemo_DATA = postgres/databases.sqsl postgres/tables.sqsl \
			 postgres/columns.sqsl postgres/indexes.sqsl \
			 postgres/roles.sqsl postgres/activity.sqsl

CLEANFILES = fgwifmx$(DLLEXT) fgwpostgres$(DLLEXT) \
	     fgwdb2cli$(DLLEXT) fgwdb2sqc$(DLLEXT) fgwsolid$(DLLEXT) \
	     fgwcb$(DLLEXT) fgwmysql$(DLLEXT) fgwnet$(DLLEXT) \
	     fgwipc$(DLLEXT) fgwjson$(DLLEXT)
