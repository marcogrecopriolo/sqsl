#       MAKEFILE.am - tests automake defs
# 
#       The Structured Query Scripting Language
#       Copyright (C) 1992-2026 Marco Greco (marcogrecopriolo@gmail.com)
#
#       Initial release: Apr 17
#       Current release: Dec 26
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
		   delimident.sqsl delimident.out \
		   net.sqsl net.out ipc.sqsl ipc.out \
		   arith.out arith.sqsl expr.out expr.sqsl \
		   expand.out expand.sqsl funcs.out funcs.sqsl \
		   hash.out hash.sqsl format.out format.sqsl \
		   control.out control.sqsl simple.out simple.sqsl \
		   aggregate.out aggregate.sqsl pattern.sqsl pattern.out \
		   clone.out clone.sqsl \
		   scanner.out scanner.sqsl \
		   regex.out regex.sqsl ifmx.out ifmx.sqsl \
		   postgres.out postgres.sqsl \
		   db2cli.out db2cli.sqsl db2sqc.out db2sqc.sqsl \
		   solid.out solid.sqsl cb.out cb.sqsl \
		   mysql.out mysql.sqsl
				
TESTS = arith.sqsl expr.sqsl expand.sqsl funcs.sqsl hash.sqsl format.sqsl \
        control.sqsl simple.sqsl aggregate.sqsl pattern.sqsl clone.sqsl \
        scanner.sqsl delimident.sqsl injection$(EXEEXT) net.sqsl ipc.sqsl \
        $(REGEXTEST) $(IFMXTEST) $(POSTGRESTEST)
TEST_EXTENSIONS = .sqsl
SQSL_LOG_COMPILER = ./test_runner.sh
AM_SQSL_LOG_FLAGS = -x=cli$(EXEEXT)

# GNU make target-specific export so delimident.sqsl runs without a wrapper shell
delimident.log: export DELIMIDENT=1

test_runner.sh: cli$(EXEEXT) $(SQSL_SOURCE_MODULE) $(IFMX_TEST_MODULE) $(POSTGRES_TEST_MODULE) fgwjson$(DLLEXT) fgwnet$(DLLEXT) fgwipc$(DLLEXT) fgwtestext$(DLLEXT) injection$(EXEEXT)

cli$(EXEEXT): ../cli/cli$(EXEEXT)
	ln -s ../cli/cli$(EXEEXT) .

fgwifmx$(DLLEXT): $(top_builddir)/$(IFMXSO)/fgwifmx$(DLLEXT)
	cp $< $@

fgwpostgres$(DLLEXT): $(top_builddir)/postgres/fgwpostgres$(DLLEXT)
	cp $< $@

fgwdb2cli$(DLLEXT): $(top_builddir)/db2cli/fgwdb2cli$(DLLEXT)
	cp $< $@

fgwdb2sqc$(DLLEXT): $(top_builddir)/db2sqc/fgwdb2sqc$(DLLEXT)
	cp $< $@

fgwsolid$(DLLEXT): $(top_builddir)/solid/fgwsolid$(DLLEXT)
	cp $< $@

fgwcb$(DLLEXT): $(top_builddir)/cb/fgwcb$(DLLEXT)
	cp $< $@

fgwmysql$(DLLEXT): $(top_builddir)/mysql/fgwmysql$(DLLEXT)
	cp $< $@

fgwnet$(DLLEXT): $(top_builddir)/net/fgwnet$(DLLEXT)
	cp $< $@

fgwipc$(DLLEXT): $(top_builddir)/ipc/fgwipc$(DLLEXT)
	cp $< $@

$(top_builddir)/$(IFMXSO)/fgwifmx$(DLLEXT):
	cd $(top_builddir)/$(IFMXSO) && $(MAKE) $(AM_MAKEFLAGS) fgwifmx$(DLLEXT)

$(top_builddir)/postgres/fgwpostgres$(DLLEXT):
	cd $(top_builddir)/postgres && $(MAKE) $(AM_MAKEFLAGS) fgwpostgres$(DLLEXT)

$(top_builddir)/net/fgwnet$(DLLEXT):
	cd $(top_builddir)/net && $(MAKE) $(AM_MAKEFLAGS) fgwnet$(DLLEXT)

$(top_builddir)/ipc/fgwipc$(DLLEXT):
	cd $(top_builddir)/ipc && $(MAKE) $(AM_MAKEFLAGS) fgwipc$(DLLEXT)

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

CLEANFILES = fgwifmx$(DLLEXT) fgwpostgres$(DLLEXT) \
	     fgwdb2cli$(DLLEXT) fgwdb2sqc$(DLLEXT) fgwsolid$(DLLEXT) fgwcb$(DLLEXT) \
	     fgwmysql$(DLLEXT) fgwnet$(DLLEXT) fgwipc$(DLLEXT)

.PHONY: check-all

check-all:
	@extra_tests=""; \
	if test -f $(top_builddir)/db2cli/fgwdb2cli$(DLLEXT); then \
	    cp $(top_builddir)/db2cli/fgwdb2cli$(DLLEXT) fgwdb2cli$(DLLEXT) || exit 1; \
	    extra_tests="$$extra_tests db2cli.sqsl"; \
	fi; \
	if test -f $(top_builddir)/db2sqc/fgwdb2sqc$(DLLEXT); then \
	    cp $(top_builddir)/db2sqc/fgwdb2sqc$(DLLEXT) fgwdb2sqc$(DLLEXT) || exit 1; \
	    extra_tests="$$extra_tests db2sqc.sqsl"; \
	fi; \
	if test -f $(top_builddir)/solid/fgwsolid$(DLLEXT); then \
	    if test -n "$$SQSL_SOLID_DSN"; then \
		cp $(top_builddir)/solid/fgwsolid$(DLLEXT) fgwsolid$(DLLEXT) || exit 1; \
		extra_tests="$$extra_tests solid.sqsl"; \
	    else \
		echo "SKIP: solid.sqsl (SQSL_SOLID_DSN not set)"; \
	    fi; \
	fi; \
	if test -f $(top_builddir)/cb/fgwcb$(DLLEXT); then \
	    if test -n "$$SQSL_CB_CONN"; then \
		cp $(top_builddir)/cb/fgwcb$(DLLEXT) fgwcb$(DLLEXT) || exit 1; \
		extra_tests="$$extra_tests cb.sqsl"; \
	    else \
		echo "SKIP: cb.sqsl (SQSL_CB_CONN not set)"; \
	    fi; \
	fi; \
	if test -f $(top_builddir)/mysql/fgwmysql$(DLLEXT); then \
	    if test -n "$$SQSL_MYSQL_CONN"; then \
		cp $(top_builddir)/mysql/fgwmysql$(DLLEXT) fgwmysql$(DLLEXT) || exit 1; \
		extra_tests="$$extra_tests mysql.sqsl"; \
	    else \
		echo "SKIP: mysql.sqsl (SQSL_MYSQL_CONN not set)"; \
	    fi; \
	fi; \
	$(MAKE) $(AM_MAKEFLAGS) check TESTS="$(TESTS) $$extra_tests"

clean-local:
	rm -f *.res cli$(EXEEXT) fgwjson$(DLLEXT) fgwtestext$(DLLEXT) testext.$(OBJEXT) injection$(EXEEXT) injection.$(OBJEXT)
