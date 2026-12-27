#	MAKEFILE.am - postgres/ecpg source automake defs
#
#	The Structured Query Scripting Language
#	Copyright (C) 1992-2026 Marco Greco (marcogrecopriolo@gmail.com)
#
#	Initial release: Nov 26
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

sqsldir = $(bindir)
nodist_sqsl_SCRIPTS = fgwpostgres$(DLLEXT)
dist_noinst_DATA = csqdc.pgc

csqdc.c: $(srcdir)/csqdc.pgc
	"$(ECPG)" -C INFORMIX -r questionmarks -t $(POSTGRES_CPPFLAGS) -o $@ $(srcdir)/csqdc.pgc

csqdc.$(OBJEXT): csqdc.c Makefile
	$(CC) $(CPPFLAGS) $(CFLAGS) $(CC_RELOC) $(CC_SRC_EXTRA) $(DNT) \
	  $(DNEED_XSL) -DFGWSOURCE $(SQSL_RUNTIME_DEFS) $(POSTGRES_CPPFLAGS) \
	  $(POSTGRES_CRT_DEFINE) -I$(top_srcdir)/sqsl -I$(top_srcdir)/oslib -c -o $@ csqdc.c
	rm csqdc.c

fgwpostgres$(DLLEXT): csqdc.$(OBJEXT)
	$(CC) $(CC_SO_FLAG) $(LDFLAGS) $(LD_SRC_EXTRA) -o $@ csqdc.$(OBJEXT) $(POSTGRES_LIBS) $(SOCKETLIBS)

CLEANFILES = csqdc.c csqdc.$(OBJEXT) fgwpostgres$(DLLEXT)
