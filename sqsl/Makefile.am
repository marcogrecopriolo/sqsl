#	MAKEFILE.am - Esql/c SQSL library automake defs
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

# sqsllib uses relocatable code just in case we want to link it in a DLL
COMPILE = $(CC) $(CC_RELOC) $(CC_EXTRA) $(SQSL_RUNTIME_CPPFLAGS) -I$(top_srcdir)/oslib \
	  $(DNEED_XSL) $(DNT) $(REGEX_DEFINE) -DFGW_DEFSOURCE='"$(SQSL_DEFAULT_SOURCE)"'
lib_LIBRARIES = libsqsl.a
libsqsl_a_SOURCES = cascc.c cexpc.c chstc.c csqpc.c ccmnc.c cfioc.c \
                    cldec.c clddc.c cldpc.c crqfc.c crqxc.c crsxc.c \
		    crxvc.c crxxc.c crxuc.c crxoc.c crxfc.c crxcc.c \
		    csqpy.y \
		    ccmnc.h cascc.h ccmpc.h cexpc.h cfioc.h cfnmc.h \
		    chstc.h cldpc.h csqhc.h csqpc.h csqec.h csqrc.h \
		    crqfc.h crqxd.h crqxp.h crsxc.h crxuc.h crxoc.h \
		    crxfc.h crxcc.h crxxd.h crxxp.h crxvc.h ctypc.h \
		    cxslc.h
libsqsl_a_LIBADD = $(OSLIBADD)
if MSVC
libsqsl_a_DEPENDENCIES = $(OSLIBADD)
endif

.y.c:
	$(YACCCMP)

$(libsqsl_a_OBJECTS): Makefile
