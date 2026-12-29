#       MAKEFILE.am - tests automake defs
# 
#       The Structured Query Scripting Language
#       Copyright (C) 1992-2017 Marco Greco (marcogrecopriolo@gmail.com)
#
#       Initial release: Apr 17
#       Current release: Jun 17
#
#       This library is free software; you can redistribute it and/or
#       modify it under the terms of the GNU Lesser General Public
#       License as published by the Free Software Foundation; either
#       version 2.1 of the License, or (at your option) any later version.
#
#       This library is distributed in the hope that it will be useful,
#       but WITHOUT ANY WARRANTY; without even the implied warranty of
#       MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
#       Lesser General Public License for more details.
#
#       You should have received a copy of the GNU Lesser General Public
#       License along with this library; if not, write to the Free Software
#       Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
#
dist_noinst_DATA = test_runner.sh testext.c injection.c \
		   delimident.sh delimident.sqsl delimident.out \
		   arith.out arith.sqsl expr.out expr.sqsl \
		   expand.out expand.sqsl funcs.out funcs.sqsl \
		   hash.out hash.sqsl format.out format.sqsl \
		   control.out control.sqsl simple.out simple.sqsl \
		   aggregate.out aggregate.sqsl pattern.sqsl pattern.out \
		   clone.out clone.sqsl \
		   scanner.out scanner.sqsl \
		   regex.out regex.sqsl ifmx.out ifmx.sqsl \
		   postgres.out postgres.sqsl
				
TESTS = arith.sqsl expr.sqsl expand.sqsl funcs.sqsl hash.sqsl format.sqsl \
        control.sqsl simple.sqsl aggregate.sqsl pattern.sqsl clone.sqsl \
        scanner.sqsl delimident.sh injection$(EXEEXT) \
        $(REGEXTEST) $(IFMXTEST) $(POSTGRESTEST)
TEST_EXTENSIONS = .sqsl
SQSL_LOG_COMPILER = ./test_runner.sh
AM_SQSL_LOG_FLAGS = -x=cli$(EXEEXT)

test_runner.sh: cli$(EXEEXT) $(SQSL_SOURCE_MODULE) $(IFMX_TEST_MODULE) $(POSTGRES_TEST_MODULE) fgwjson$(DLLEXT) fgwtestext$(DLLEXT) injection$(EXEEXT)

cli$(EXEEXT): ../cli/cli$(EXEEXT)
	ln -s ../cli/cli$(EXEEXT) .

fgwifmx$(DLLEXT): $(top_builddir)/$(IFMXSO)/fgwifmx$(DLLEXT)
	cp $< $@

fgwpostgres$(DLLEXT): $(top_builddir)/postgres/fgwpostgres$(DLLEXT)
	cp $< $@

$(top_builddir)/$(IFMXSO)/fgwifmx$(DLLEXT):
	cd $(top_builddir)/$(IFMXSO) && $(MAKE) $(AM_MAKEFLAGS) fgwifmx$(DLLEXT)

$(top_builddir)/postgres/fgwpostgres$(DLLEXT):
	cd $(top_builddir)/postgres && $(MAKE) $(AM_MAKEFLAGS) fgwpostgres$(DLLEXT)

fgwjson$(DLLEXT): ../json/fgwjson$(DLLEXT)
	cp $< $@

sqslsrcdir = $(top_srcdir)
EXT_COMPILE = $(CC) $(CC_RELOC) $(CC_SRC_EXTRA) $(DNT) -DFGWSOURCE $(SQSL_RUNTIME_DEFS) \
	      $(DNEED_XSL) -I$(sqslsrcdir)/sqsl -I$(sqslsrcdir)/oslib

testext.$(OBJEXT): testext.c
	$(EXT_COMPILE) -c -o $@ $<

fgwtestext$(DLLEXT): testext.$(OBJEXT)
	$(CC) $(CC_SO_FLAG) $(LD_SRC_EXTRA) -o $@ testext.$(OBJEXT)

INJ_COMPILE = $(CC) $(CC_EXTRA) $(SQSL_RUNTIME_CPPFLAGS) $(DNT) \
	      -I$(sqslsrcdir)/sqsl -I$(sqslsrcdir)/oslib

injection.$(OBJEXT): injection.c
	$(INJ_COMPILE) -c -o $@ $<

injection$(EXEEXT): injection.$(OBJEXT) $(top_builddir)/sqsl/libsqsl.a
	$(SQSL_CCLD) $(SQSL_LINK_FLAGS) -o $@ injection.$(OBJEXT) $(top_builddir)/sqsl/libsqsl.a $(OSLINK) $(SQSL_RUNTIME_LIBS) $(READLINE_LIBRARY) $(REGEX_LIBRARY)

CLEANFILES = fgwifmx$(DLLEXT) fgwpostgres$(DLLEXT)

clean-local:
	rm -f *.res cli$(EXEEXT) fgwjson$(DLLEXT) fgwtestext$(DLLEXT) testext.$(OBJEXT) injection$(EXEEXT) injection.$(OBJEXT)
