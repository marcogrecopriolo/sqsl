#	MAKEFILE.am - solid source automake defs
#
#	The Structured Query Scripting Language
#	Copyright (C) 1992-2026 Marco Greco (marcogrecopriolo@gmail.com)
#
#	Initial release: Feb 05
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

#
# I know about libtool, and I know this is a dirty hack, but heck, automake is
# the perfect example of an inflexible tool unwilling to facilitate tasks.
# I want to name shared objects my way, place them where I want and require
# flexible extensions, all of which neither libtool nor automake, for that
# matter, are able to provide.
# With bin_PROGRAMS, EXEEXT gets in the way. LIBRARIES can't go in bin and 
# and get built statically anyway. This is the least dirty option.
#
COMPILE = $(CC) $(CC_RELOC) $(CC_SRC_EXTRA) $(SOLIDDEFS) $(DNT) -DFGWSOURCE $(SQSL_RUNTIME_DEFS) \
	  $(DNEED_XSL) -I$(top_srcdir)/sqsl -I$(top_srcdir)/oslib "-I$(SOLIDDIR)/include"
sqsldir = $(bindir)

nodist_sqsl_SCRIPTS = fgwsolid$(DLLEXT)
dist_noinst_DATA = solid.c

# FIXME - work out dependencies
.c.$(OBJEXT):
	$(COMPILE) -c -o $@ $<

$(top_srcdir)/solidimpodbcu.a:
	(cd "$(SOLIDDIR)/lib" && nm solidimpodbcu.lib) > solid.nm && \
	$(AWK) 'BEGIN { print "EXPORTS" } $$2 == "T" && $$3 !~ /^\./ { sub(/\r$$/, "", $$3); sub(/^_+/, "", $$3); if (!seen[$$3]++) print $$3; s=$$3; sub(/@.*/, "", s); if (s!=$$3 && !seen[s]++) print s }' solid.nm > $(top_srcdir)/solid.def && \
	rm -f solid.nm && \
	dlltool --def $(top_srcdir)/solid.def \
	        --dll "$(SOLIDDLL)" \
	        -k --output-lib $@

#rats! only gmake supports $^
#order is important!
fgwsolid$(DLLEXT): solid.$(OBJEXT) $(SOLIDEXTRA)
	$(SOLIDLINK) $(LD_SRC_EXTRA) -o $@ solid.$(OBJEXT) $(SOLIDEXTRA) $(SOLIDLIBS)

clean-local:
	rm -f *$(DLLEXT) *.$(OBJEXT)

solid.$(OBJEXT): Makefile
