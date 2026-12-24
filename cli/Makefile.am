#	MAKEFILE.am - Command Line Interface automake defs
#
#	The Structured Query Scripting Language
#	Copyright (C) 1992-2021 Marco Greco (marcogrecopriolo@gmail.com)
#
#	Initial release: Feb 05
#	Current release: Aug 21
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

# FIXME c4gl and esql can't handle -D defines with embedded spaces
COMPILE = $(CC) $(CC_EXTRA) $(getopt_flags) $(SQSL_RUNTIME_CPPFLAGS) -I$(top_srcdir)/sqsl \
	    -I$(top_srcdir)/oslib \
	    $(READLINE_DEFINE) $(TERMIO_DEFINE) $(DNT) -DVERSION="\"$(VERSION)\"" \
	    -DPACKAGE_NAME="\"$(PACKAGE_NAME)\"" \
            -DPACKAGE_DATE="\"$(PACKAGE_DATE)\"" -DCOMP_NAME="\"cli\""

CCLD = $(SQSL_CCLD)
bin_PROGRAMS = cli
cli_SOURCES = cli.c args.c csqmc.c csqmc.h
LDADD = $(SQSL_LINK_FLAGS) $(top_builddir)/sqsl/libsqsl.a $(OSLINK) $(SQSL_RUNTIME_LIBS) $(READLINE_LIBRARY) $(REGEX_LIBRARY)

$(cli_OBJECTS): Makefile

all-local: $(SQSL_SOURCE_MODULE)

$(SQSL_SOURCE_MODULE): $(top_builddir)/$(SQSL_SOURCE_DIR)/$(SQSL_SOURCE_MODULE)
	cp $< $@

$(top_builddir)/$(SQSL_SOURCE_DIR)/$(SQSL_SOURCE_MODULE):
	cd $(top_builddir)/$(SQSL_SOURCE_DIR) && $(MAKE) $(AM_MAKEFLAGS) $(SQSL_SOURCE_MODULE)

CLEANFILES = fgwifmx$(DLLEXT) fgwpostgres$(DLLEXT)

if MSVC
LDADD += getopt.$(OBJEXT)
args.$(OBJEXT): getopt_flags = -I"$(top_srcdir)/share" -FIgetopt.h
args.$(OBJEXT): $(top_srcdir)/share/getopt.h
getopt.$(OBJEXT): $(top_srcdir)/share/getopt.c $(top_srcdir)/share/getopt.h
	$(CC) -c -o $@ $<
CLEANFILES += getopt.$(OBJEXT)
endif
