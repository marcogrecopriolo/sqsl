#	MAKEFILE.am - Qt Interface automake defs
#
#	The Structured Query Scripting Language
#	Copyright (C) 1992-2021 Marco Greco (marcogrecopriolo@gmail.com)
#
#	Initial release: Aug 21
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

QT_CXXFLAGS = @QT_CXXFLAGS@
QT_LIBS     = @QT_LIBS@
MOC         = @QT_MOC@
UIC         = @QT_UIC@
RCC         = @QT_RCC@

COMP_NAME = $(basename $(bin_PROGRAMS))

# FIXME c4gl and esql can't handle -D defines with embedded spaces
COMPILE = $(CC) $(CC_EXTRA) $(getopt_flags) $(SQSL_RUNTIME_CPPFLAGS) -I$(top_srcdir)/sqsl \
	    -I$(top_srcdir)/oslib \
            $(DNT) -DVERSION="\"$(VERSION)\"" \
            -DPACKAGE_NAME="\"$(PACKAGE_NAME)\"" \
            -DPACKAGE_DATE="\"$(PACKAGE_DATE)\"" -DCOMP_NAME="\"$(COMP_NAME)\""

CXXCOMPILE = $(CXX) $(CC_EXTRA) $(SQSL_RUNTIME_CPPFLAGS) -I$(top_srcdir)/sqsl \
	    $(QT_CXXFLAGS) \
	    -I$(top_srcdir)/oslib $(DNT) -DCOMP_NAME=\"$(COMP_NAME)\"

CXXLD = $(qt_link_env) $(SQSL_CXXLD)
LDADD = $(SQSL_LINK_FLAGS) qrc_resources.$(OBJEXT) moc_qtdemo.$(OBJEXT) \
	 $(top_builddir)/sqsl/libsqsl.a $(OSLINK) $(SQSL_RUNTIME_LIBS) $(QT_LIBS)

if BUILD_QTDEMO
bin_PROGRAMS = qtdemo
all-local: $(SQSL_SOURCE_MODULE)

$(SQSL_SOURCE_MODULE): $(top_builddir)/$(SQSL_SOURCE_DIR)/$(SQSL_SOURCE_MODULE)
	cp $< $@

$(top_builddir)/$(SQSL_SOURCE_DIR)/$(SQSL_SOURCE_MODULE):
	cd $(top_builddir)/$(SQSL_SOURCE_DIR) && $(MAKE) $(AM_MAKEFLAGS) $(SQSL_SOURCE_MODULE)
endif

CLEANFILES = fgwifmx$(DLLEXT) fgwpostgres$(DLLEXT)
qtdemo_SOURCES = qtdemo.cpp qtdemo.h args.c csqmc.c csqmc.h qtdemo.ui resources.qrc
EXTRA_DIST = icons/sqsl.png icons/new.png icons/open.png icons/save.png icons/save_as.png \
	     icons/run.png icons/stop.png icons/html.png icons/copy.png icons/cut.png \
	     icons/delete.png icons/paste.png icons/undo.png
EXTRA_qtdemo_DEPENDENCIES = qrc_resources.$(OBJEXT)

if MSVC
qt_link_env = LIB="@QT_LIB_PATH@$$LIB"
LDADD += getopt.$(OBJEXT)
args.$(OBJEXT): getopt_flags = -I"$(top_srcdir)/share" -FIgetopt.h
args.$(OBJEXT): $(top_srcdir)/share/getopt.h
getopt.$(OBJEXT): $(top_srcdir)/share/getopt.c $(top_srcdir)/share/getopt.h
	$(CC) -c -o $@ $<
CLEANFILES += getopt.$(OBJEXT)
endif

qtdemo.$(OBJEXT): ui_qtdemo.h

ui_qtdemo.h: qtdemo.ui Makefile
	"$(UIC)" -o $@ $<

qrc_resources.cpp: resources.qrc Makefile
	"$(RCC)" -o $@ $<

moc_qtdemo.cpp: qtdemo.h Makefile
	"$(MOC)" -o $@ $<

clean-local:
	rm -f ui_qtdemo.h moc_qtdemo.cpp moc_predefs.h qrc_resources.cpp

$(qtdemo_OBJECTS): Makefile
