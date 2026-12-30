dnl	CONFIGURE.ac - Master autoconf defs
dnl	
dnl	The Structured Query Scripting Language
dnl	Copyright (C) 1992-2026 Marco Greco (marcogrecopriolo@gmail.com)
dnl	
dnl	Initial release: Feb 05
dnl	Current release: Dec 26
dnl
dnl	This library is free software; you can redistribute it and/or
dnl	modify it under the terms of the GNU Lesser General Public
dnl	License as published by the Free Software Foundation; either
dnl	version 2.1 of the License, or (at your option) any later version.
dnl	
dnl	This library is distributed in the hope that it will be useful,
dnl	but WITHOUT ANY WARRANTY; without even the implied warranty of
dnl	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
dnl	Lesser General Public License for more details.
dnl	
dnl	You should have received a copy of the GNU Lesser General Public
dnl	License along with this library; if not, write to the Free Software
dnl	Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA

AC_INIT(sqsl, 0.15)
AC_CONFIG_AUX_DIR(./utils)
AM_INIT_AUTOMAKE
AM_MAINTAINER_MODE
dnl Accept short spellings for the runtime selection options.
m4_divert_text([DEFAULTS], [
for sqsl_arg
do
    shift
    case "$sqsl_arg" in
      --prefer-informix) set -- "$@" --enable-prefer-informix ;;
      --avoid-c4gl) set -- "$@" --disable-c4gl ;;
      *) set -- "$@" "$sqsl_arg" ;;
    esac
done
])
AC_SUBST(PACKAGE_DATE, esyscmd(date "+\"%Y-%m-%d %H:%M:%S %z\""))
AC_PREFIX_DEFAULT(`pwd`/distbin/sqsl)

#
# need a local tmp
#
mkdir tmp 2>&-

# AC_PROG_AWK	# apparently already done by AM_INIT_AUTOMAKE

# since we pass arguments starting with - to fglpp
# we need to understand if we have to use -- (gawk, for instance)
# not to have it confused!
awkver=`$AWK --version 2>&- | grep GNU`
if test -n "$awkver"
then
    AC_SUBST(AWKDEL, "--")
fi

#
# Determine the operating system
#
AC_MSG_CHECKING(operating system)
OS=`uname -s`
AC_MSG_RESULT($OS)
TARGET=$OS

#
# and the c compiler (AC_PROG_CC doesn't cut it I'm afraid)
#
case "$OS" in
  MINGW*|MSYS*|Windows_NT) windows_cc=cl ;;
esac
sqsl_cc=$CC
AC_CHECK_PROGS([sqsl_cc], [${INFORMIXC:+"$INFORMIXC"} $windows_cc cc gcc], [no])
CC=$sqsl_cc
if test "$CC" = "no"
then
    AC_ERROR("a c compiler is required")
fi
AC_MSG_CHECKING([whether the C compiler is MSVC])
cat > conftest.c <<'EOF'
#ifdef _MSC_VER
sqsl_compiler_msvc
#elif defined(__MINGW32__)
sqsl_compiler_mingw
#endif
EOF
sqsl_compiler=`$CC -E conftest.c 2>&AS_MESSAGE_LOG_FD | grep '^sqsl_compiler_'`
msvc=no
case "$sqsl_compiler" in
  sqsl_compiler_msvc*)
    msvc=yes
    TARGET=MSVC
    CC="$am_aux_dir/compile $CC -nologo"
    CXX="$am_aux_dir/compile ${CXX:-cl} -nologo"
    AR=${AR:-lib.exe}
    ;;
  sqsl_compiler_mingw*)
    case "$OS" in
      MSYS*|MINGW*|Windows_NT) TARGET=MinGW ;;
    esac
    ;;
esac
rm -f conftest.c
AC_MSG_RESULT([$msvc])
AM_CONDITIONAL([MSVC], [test "$msvc" = yes])
#
# we need to make sure we have an ANSI compiler (AC_PROG_CC_STDC()
# does way more thab that
#
if test "$msvc" = no
then
    AC_MSG_CHECKING(for an ANSI C compiler)
    echo 'int main(int argc, char **argv){}' > /tmp/ansi$$.c
    if test -n "`$CC /tmp/ansi$$.c -o /tmp/ansi$$ 2>&1`"
    then
	AC_ERROR("an ANSI C compiler is required")
    else
	AC_MSG_RESULT(done)
    fi
    rm /tmp/ansi$$*
fi

AC_CHECK_SIZEOF(long)

#
# now based on the operating system and c compiler in use, set a whole bunch
# of things
#
case "$TARGET" in
  MSVC)
    AC_SUBST(CC_SO_FLAG, "-Wl[,]-DLL")
    AC_SUBST(CC_EXTRA, "-FIio.h -FIsys/types.h")
    AC_SUBST(CC_SRC_EXTRA, "-FIio.h")
    AC_SUBST(DNT, "-DNT -DMVS -DWIN32_LEAN_AND_MEAN")
    AC_SUBST(DLLEXT, ".dll")
    AC_SUBST(OSLIBS, 'libsqslos.a')
    AC_SUBST(OSLIBADD, '$(top_builddir)/oslib/coslc.$(OBJEXT)')
    ;;
  MinGW)
    AC_SUBST(DNT, "-DNT")
    AC_SUBST(CC_EXTRA, "-D__USE_MINGW_ANSI_STDIO=1")
    AC_SUBST(CC_SRC_EXTRA, "-D__USE_MINGW_ANSI_STDIO=1")
    AC_SUBST(CC_SO_FLAG, "-shared")
    AC_SUBST(DLLEXT, ".dll")
    AC_SUBST(LD_EXTRA, "-Wl[,]--wrap=main")
    AC_SUBST(OSLIBS, 'libsqslos.a')
    AC_SUBST(OSLIBADD, '$(top_builddir)/oslib/coslc.$(OBJEXT)')
    ;;
  CYGWIN*)
    AC_SUBST(CC_SO_FLAG, "-shared")
    AC_SUBST(DLLEXT, ".dll")
    AC_ARG_WITH(cygwin,
	        [  --with-cygwin			uses the native cygwin API,
  --without-cygwin		uses the native windows API (default) ],
		[
#
# Run this if -with or -without was specified
#
		    if test "$withval" != "no" 
		    then
			if test "$withval" != "dynamic"
			then
			    use_cygwin=static
			else
			    use_cygwin=dynamic
			fi
		    else
			use_cygwin=no
		    fi
		],
		[
#
# nothing in the comamand line means no
#
		    use_cygwin=no
		])

    case "$use_cygwin" in
      static)
	AC_SUBST(DNT, "-DNT -DCYGSTATIC")
	AC_SUBST(CC_SRC_EXTRA, "-mno-cygwin")
	AC_SUBST(LD_SRC_EXTRA, "-mno-cygwin")
	AC_SUBST(OSLIBS, 'libsqslos.a')
	AC_SUBST(OSLIBADD, '$(top_srcdir)/oslib/coslc.o')
	;;

      dynamic)
#
#  if you are perusing configure and found this, be aware that this has been
#  put together for testing purposes, and chances are that your child
#  processes will segv right after the fork() call
#
	AC_SUBST(DNT, "-DNT -DCYGDYNAMIC")
	AC_SUBST(CC_EXTRA, "-mno-cygwin -D__USE_MINGW_ANSI_STDIO=1")
	AC_SUBST(LD_EXTRA, "-mno-cygwin -Wl[,]--wrap=main")
	AC_SUBST(CC_SRC_EXTRA, "-mno-cygwin -D__USE_MINGW_ANSI_STDIO=1")
	AC_SUBST(LD_SRC_EXTRA, "-mno-cygwin")
	AC_SUBST(OSLIBD, 'libsqslos$(DLLEXT)')
	AC_SUBST(OSLINK, '$(top_srcdir)/oslib/libsqslos$(DLLEXT)')
	cygstatic="no"
	;;

      *)
	AC_SUBST(DNT, "-DNT")
	AC_SUBST(CC_EXTRA, "-mno-cygwin -D__USE_MINGW_ANSI_STDIO=1")
	AC_SUBST(LD_EXTRA, "-mno-cygwin -Wl[,]--wrap=main")
	AC_SUBST(CC_SRC_EXTRA, "-mno-cygwin -D__USE_MINGW_ANSI_STDIO=1")
	AC_SUBST(LD_SRC_EXTRA, "-mno-cygwin")
	AC_SUBST(CC_OSL_EXTRA, "-mno-cygwin")
	AC_SUBST(OSLIBS, 'libsqslos.a')
	AC_SUBST(OSLIBADD, '$(top_srcdir)/oslib/coslc.o')
	cygstatic="no"
    esac
    ;;
  Darwin)
    # SQSL modules resolve interpreter symbols from the loading executable.
    AC_SUBST(CC_LD_FLAG, "-Wl[,]-export_dynamic")
    AC_SUBST(CC_SO_FLAG, "-dynamiclib -Wl[,]-undefined[,]dynamic_lookup")
    AC_SUBST(CC_RELOC, "-fPIC")
    AC_SUBST(OSLIBS, 'libsqslos.a')
    AC_SUBST(OSLIBADD, '$(top_srcdir)/oslib/coslc.o')
    AC_SUBST(DLLEXT, ".dylib")
    noimpl="-Wno-implicit-function-declaration"
    ;;
  *)
    case "$OS" in
      HP-UX)
	AC_SUBST(CC_SO_FLAG, "-b")
	cc_reloc="+Z"
	cc_static="-noshared"
	;;
      AIX)
	AC_SUBST(CC_SO_FLAG, "-G")
	cc_xtra="-qlanglvl=ansi"
	cc_static="-bstatic"
	;;
      SunOS)
	AC_SUBST(CC_SO_FLAG, "-G")
	cc_reloc="-xcode=pic32"
	cc_xtra="-Xa"
	cc_static="-B static"
	;;
      *)
	AC_SUBST(CC_SO_FLAG, "-G")
	;;
    esac
#
# we need to be able to export symbols to dynamically loaded shared objects
# ac_cv_c_compiler_gnu is unreliable, so we do it our own way
# to top it off, not all compilers return non zero on invalid options
# hence the stderr hack...
#
    echo "int main(){}" > /tmp/dyn$$.c
    if test -z "`$CC -rdynamic /tmp/dyn$$.c -o /tmp/dyn$$ 2>&1`"
    then
	AC_SUBST(CC_LD_FLAG, "-rdynamic")
	AC_SUBST(CC_SO_FLAG, "-shared")
	AC_SUBST(CC_RELOC, "-fPIC")
	cc_static="-static"
	noimpl="-Wno-implicit-function-declaration"
    else
	AC_SUBST(CC, "$CC $cc_xtra")
	AC_SUBST(CC_RELOC, "$cc_reloc")
    fi
    echo "int main() { dlerrno(); }" > /tmp/dyn$$.c
    if test -z "`$CC -ldl /tmp/dyn$$.c -o /tmp/dyn$$ 2>&1`"
    then
	AC_SUBST(CC_OSL_EXTRA, "-DHAVE_DLERRNO")
    fi
    rm /tmp/dyn$$*
    AC_SUBST(OSLIBS, 'libsqslos.a')
    AC_SUBST(OSLIBADD, '$(top_srcdir)/oslib/coslc.o')
    AC_SUBST(DLLEXT, ".so")
    ;;
esac

#...and pass it along to esql/c4gl
AC_SUBST(INFORMIXC, "$CC $cc_xtra")

# where platforms don't export symbols to dynamically loaded shared objects
# (read, NT, what else?), we use functional pointers
if test -n "$DNT"
then
    AC_SUBST(DNEED_XSL, "-DNEED_XSL")
fi

#
# static linking required?
#
AC_ARG_ENABLE(static-link, 
  [  --enable-static-link		build statically linked binaries
  --disable-static-link		(default) build dynamically linked binaries ],
  [ if test "$enableval" = "full"
    then
	AS_IF([test "$TARGET" = Darwin],
	    [AC_MSG_ERROR([macOS does not support fully static executables])])
	AC_SUBST(CC_LD_STATIC, "$cc_static")
    fi
    if test "$enableval" != "no"
    then
	AC_SUBST(ESQL_STATIC, -static)
    fi ])

#
# look for socket stuff
#
if test -z "$DNT"
then
    old_libs=$LIBS
    AC_SUBST(LIBS, "")
    AC_SEARCH_LIBS(socket, ['socket' 'net'])
    AC_SEARCH_LIBS(gethostbyname, ['nsl'])
    AC_SUBST(SOCKETLIBS, $LIBS)
    AC_SUBST(LIBS, $old_libs)
    AC_SUBST(NETSO, net)
    AC_SUBST(IPCSO, ipc)
else
    AS_IF([test "$msvc" = yes],
	[AC_SUBST(SOCKETLIBS, 'ws2_32.lib')],
	[AC_SUBST(SOCKETLIBS, '-lwsock32')])
    AC_SUBST(NETSO, net)
    AC_SUBST(IPCSO, ipc)
fi

#
# check for readline library + header files
# this will do an automatic AC_PROG_CC and other things. Pity I'll have to
# undo some
# FIXME this is crying out for macros
#
# first, try user hints
#
AC_ARG_WITH(readline,
  [  --with-readline=<lib_specs>	location and name of readline library
  --without-readline		disable readline detection ],
  [
#
# Run this if -with or -without was specified
#
    if test "$withval" != "no"
    then
	if test "$withval" != "yes"
	then
	    AC_CACHE_CHECK([for a readline compatible library],
				ac_cv_lib_readline, [
				ORIG_LIBS=$LIBS
				LIBS="$CC_EXTRA $ORIG_LIBS $withval"
				ORIG_LDFLAGS=$LDFLAGS
				LDFLAGS="$CC_LD_STATIC"
				ac_cv_lib_readline=no
				AC_TRY_LINK_FUNC(readline, [
				    AC_TRY_LINK_FUNC(add_history,
						ac_cv_lib_readline=$withval)
				])
				LIBS="$ORIG_LIBS"
				LDFLAGS="$ORIG_LDFLAGS"
			      ])
	    if test "$ac_cv_lib_readline" != "no"
	    then
		READLINE_DEFINE=-DREADLINE_LIBRARY
		READLINE_LIBRARY=$ac_cv_lib_readline
	    fi
	else
	    READLINE_WANTED=yes
	fi
    else
	 READLINE_WANTED=no
    fi
  ], [
#
# no suggestion means go look for it
#
    if test "$cygstatic" != "no"
    then
	READLINE_WANTED=yes
    fi
])
if test "$READLINE_WANTED" = "yes"
then
#
# if not specified by caller, search in standard places
#
    AC_CACHE_CHECK([for a readline compatible library],
			ac_cv_lib_readline, [
			ORIG_LIBS=$LIBS
			ORIG_LDFLAGS=$LDFLAGS
			ac_cv_lib_readline=no
			for readline_lib in readline edit editline
			do
			    for termcap_lib in "" termcap curses ncurses
			    do
				if test -z "$termcap_lib"
				then
				    TRY_LIB="-l$readline_lib"
				else
				    TRY_LIB="-l$readline_lib -l$termcap_lib"
				fi
				LIBS="$ORIG_LIBS $TRY_LIB"
				LDFLAGS="$CC_LD_STATIC"
				AC_TRY_LINK_FUNC(readline, [
				    AC_TRY_LINK_FUNC(add_history,
						    ac_cv_lib_readline=$TRY_LIB)
				])
				LIBS="$ORIG_LIBS"
				LDFLAGS="$ORIG_LDFLAGS"
				if test "$ac_cv_lib_readline" != "no"
				then
				    break 2
				fi
			    done
			done
		      ])
#
# skip headers check - we use readline at a very basic levels, and really
# can't be bothered to go through all sort of hoops to understand where they
# are...
#
    if test "$ac_cv_lib_readline" != "no"
    then
	READLINE_DEFINE=-DREADLINE_LIBRARY
	READLINE_LIBRARY=$ac_cv_lib_readline
    fi
fi
AC_SUBST(READLINE_DEFINE)
AC_SUBST(READLINE_LIBRARY)

#
# Check for termios / termio (password masking in cli on non-NT systems)
#
TERMIO_DEFINE=
if test -z "$DNT"
then
    AC_CHECK_HEADER([termios.h],
	[TERMIO_DEFINE=-DHAVE_TERMIOS_H],
	[AC_CHECK_HEADER([termio.h],
	    [TERMIO_DEFINE=-DHAVE_TERMIO_H
	     AC_CHECK_HEADER([sys/ioctl.h],
		[TERMIO_DEFINE="$TERMIO_DEFINE -DHAVE_SYS_IOCTL_H"])])])
fi
AC_SUBST(TERMIO_DEFINE)

#
# Check for regex
# FIXME ditto
#
# first, try user hints
#
AC_ARG_WITH(regex,
  [  --with-regex=<lib_specs>	location and name of regex library
  --without-regex		disable regex detection ],
  [
#
# Run this if -with or -without was specified
#
    if test "$withval" != "no"
    then
	if test "$withval" != "yes"
	then
	    AC_CACHE_CHECK([for a regex compatible library],
				ac_cv_lib_regex, [
				ORIG_LIBS=$LIBS
				LIBS="$CC_EXTRA $ORIG_LIBS $withval"
				ORIG_LDFLAGS=$LDFLAGS
				LDFLAGS="$CC_LD_STATIC"
				ac_cv_lib_regex="no"
				AC_TRY_LINK_FUNC(regexec,
						ac_cv_lib_regex=$withval)
				LIBS="$ORIG_LIBS"
				LDFLAGS="$ORIG_LDFLAGS"
#
# look for regex.h
# FIXME ditto
#
				ac_cv_regex_h="no"
				if test `expr substr "$ac_cv_lib_regex" 1 1` \
					!= "/"
				then
				    ac_rh_dir=/usr
				else
				    ac_rh_dir=`dirname "$ac_cv_lib_regex"`
				fi
				while test "$ac_rh_dir" != "/" -a \
				           "$ac_rh_dir" != "."
				do
				    if test -f "$ac_rh_dir"/include/regex.h
				    then
					ac_cv_regex_h="$ac_rh_dir"/include
					break
				    fi
				    ac_rh_dir=`dirname "$ac_rh_dir"`
				done
				AS_IF([test "$ac_cv_regex_h" = no], [
				    AC_COMPILE_IFELSE([AC_LANG_PROGRAM([[#include <regex.h>]])],
					[ac_cv_regex_h=],
					[ac_cv_lib_regex=no])
				])
			      ])
	    if test "$ac_cv_lib_regex" != "no"
	    then
		REGEX_DEFINE="-DHAVE_REGEX${ac_cv_regex_h:+ -I$ac_cv_regex_h}"
		REGEX_LIBRARY=$ac_cv_lib_regex
	    fi
	else
	    REGEX_WANTED=yes
	fi
    else
	 REGEX_WANTED=no
    fi
  ], [
#
# no suggestion means go look for it
#
    if test "$cygstatic" != "no"
    then
	REGEX_WANTED=yes
    fi
])
if test "$REGEX_WANTED" = "yes"
then
#
# if not specified by caller, search in standard places
#
    AC_CACHE_CHECK([for a regex compatible library],
			ac_cv_lib_regex, [
			ORIG_LDFLAGS=$LDFLAGS
			LDFLAGS="$LDFLAGS $CC_LD_STATIC"
			AC_LINK_IFELSE([AC_LANG_PROGRAM([[#include <regex.h>]], [[
			    regex_t pattern;
			    int result;

			    if (regcomp(&pattern, "", REG_EXTENDED) != 0)
				return 1;
			    result = regexec(&pattern, "", 0, 0, 0);
			    regfree(&pattern);
			    return result;
			]])], [ac_cv_lib_regex=yes], [ac_cv_lib_regex=no])
			LDFLAGS="$ORIG_LDFLAGS"
		      ])
    if test "$ac_cv_lib_regex" != "no"
    then
	REGEX_DEFINE="-DHAVE_REGEX"
	REGEX_LIBRARY=
	AC_SUBST(REXEC_LIBRARY)
	AC_SUBST(REGEXTEST, regex.sqsl)
    fi
fi
AC_SUBST(REGEX_DEFINE)
AC_SUBST(REGEX_LIBRARY)

#
# AC_PROG_CC sets a whole bunch of flags which throw several spanners in the
# works, so undo some of AC_PROG_CC work's and start anew
#
AC_SUBST(CC, $INFORMIXC)

AM_PROG_AR
AC_PROG_RANLIB
AS_IF([test "$msvc" = yes], [RANLIB=:])
#
# check for bison, fallback on yacc (AC_PROG_YACC just doesn't cut it)
#
AC_CHECK_PROG(YACCCMP, bison, yes)
if test "$YACCCMP" = "yes"
then
    AC_SUBST(YACCCMP, 'bison -b $* -p $* -o $*.c $<')
else
    AC_CHECK_PROG(YACCCMP, byacc, yes)
    if test "$YACCCMP" = "yes"
    then
	AC_SUBST(YACCCMP, 'byacc -b $* -p $* -o $*.c $<')
    else
	AC_CHECK_PROG(YACCCMP, yacc, yes)
	if test "$YACCCMP" = "yes"
	then
	    cat <<! > /tmp/t$$.y
%token T
%pure-parser
%%

grammar: T {}
;
!
	    if test -z "`yacc /tmp/t$$.y 2>&1`"
	    then
		AC_SUBST(YACCCMP, 'yacc $<; mv y.tab.c $*.c')
	    else
		AC_SUBST(YACCCMP, '${top_srcdir}/tools/yacc $< $*.c')
		AC_MSG_WARN(This yacc does not generate pure parsers
			    Please check the readme file)
	    fi
	    rm y.tab.c /tmp/t$$.y 2>&1
	else
	    AC_MSG_ERROR(One of bison or yacc is required to build sqsl)
	fi
    fi
fi
#
# this is to keep automake quiet
#
AC_SUBST(YACC, yacc)

#
# Detect the optional Informix drivers and 4gl compiler.
# FIXME some esql/c die if awk terminates early
# FIXME we rely on esql / c4gl to link dl
#
AC_CHECK_PROG(ESQLVER, esql,
  `esql -V | $AWK '/Version/ { $0=$NF; FS="."; $0=$0; print $1 $2 }'`)
AC_ARG_ENABLE([c4gl],
    [AS_HELP_STRING([--avoid-c4gl], [skip Informix 4gl and its runtime override])],
    [], [enable_c4gl=yes])
AS_IF([test "$enable_c4gl" = no], [
    I4GLVER=
    I4GLUI=
], [
    AC_CHECK_PROG(I4GLVER, c4gl,
      `c4gl -V | $AWK '/Version/ { $0=$NF; FS="."; $0=$0; print $1 $2 }'`)
])
dnl FIXME c4gl and esql can't handle -D defines with embedded spaces
if test -z "$ESQLVER" && test -n "$I4GLVER"
then
    AC_SUBST(ESQL, "c4gl -DI4GLVER=$I4GLVER")
    AC_SUBST(ESQLINC, $INFORMIXDIR/incl/tools)
    if test "$I4GLVER" -lt 600
    then
	AC_SUBST(IFMXSO, ifmx4)
    else
	AC_SUBST(IFMXSO, ifmx)
    fi
elif test -n "$ESQLVER"
then
    AC_SUBST(ESQLDEFS, "-DESQLVER=$ESQLVER")
    case "$TARGET" in
      MSVC)
	esqlinc=`cygpath -m "$INFORMIXDIR/incl/esql"`
	AC_SUBST(ESQL, "esql -DESQLVER=$ESQLVER")
	AC_SUBST(ESQLINC, "\"$esqlinc\"")
	;;
      CYGWIN*)
	AC_SUBST(ESQL, '${top_srcdir}/tools/esqlcyg -DESQLVER='"$ESQLVER")
#
# it's a hack, but it allows to keep things simple
#
	esqlinc=`cygpath -u "$INFORMIXDIR/incl/esql"`
	AC_SUBST(ESQLINC, "\"$esqlinc\" -D\"__int64=long long\"")
	;;
      *)
	AC_SUBST(ESQL, "esql -DESQLVER=$ESQLVER")
	AC_SUBST(ESQLINC, $INFORMIXDIR/incl/esql)
	;;
    esac
    AC_SUBST(IFMXSO, ifmx)
fi
if test -n "$I4GLVER"
then
    AC_SUBST(C4GL, "c4gl -DI4GLVER=$I4GLVER")
    AC_SUBST(I4GLUI, "i4gl i4gldemo")
    if test $I4GLVER -gt 499
    then
	AC_SUBST(SQ_freecurs, free)
    else
	AC_SUBST(SQ_freecurs, "--free")
    fi
    mkdir tmp 2>&-
fi

#
# look for Aubit 4gl
#
AS_IF([test "$msvc" = no], [
    AC_CHECK_PROG(A4GLVER, 4glpc,
      `4glpc --version | $AWK '/Version/ { print $2 }'`)
], [A4GLVER=])
if test -n "$A4GLVER" && test -z "$ESQLVER"
then
    AC_MSG_WARN([Skipping the Aubit 4gl client because it requires Informix esql])
elif test -n "$A4GLVER"
then
    case "$TARGET" in
      CYGWIN*)
	AC_SUBST(AUBITINCLDIR, `cygpath -u $AUBITDIR`/incl)
	AC_SUBST(A4GL_EC_COMP, 'sh ${top_srcdir}/tools/esqlcyg')
#
# MinGW sets the default stack @ 2M, and this triggers all sorts of unexpected
# segvs. 10M much better.
#
	AC_SUBST(A4GL_LINK,
		'sh ${top_srcdir}/tools/esqlcyg -Wl[,]--stack=10485760')
	AC_SUBST(A4GL_SETTINGSDIR, '\dummy')
	if test "$cygstatic" != "no"
	then
	    AC_MSG_WARN(Aubit is not supported on native cygwin ports)
	else
	    AC_SUBST(A4GLUI, "aubit4gl aubitdemo")
	fi
	;;
      *)
	AC_SUBST(A4GL_SETTINGSDIR, "$AUBITDIR/tools/4glpc/settings")
	AC_SUBST(AUBITINCLDIR, $AUBITDIR/incl)
	AC_SUBST(A4GLUI, "aubit4gl aubitdemo")
	;;
    esac
    AC_SUBST(A4GL, "4glpc -DA4GL -K")
    AC_SUBST(A4GL_SQLTYPE, "esql")
    AC_SUBST(A4GL_LEXTYPE, "EC")
    AC_SUBST(A4GL_LEXDIALECT, "INFORMIX")
fi
#
# (AUBEXT needs to be set anyhow even if Aubit is not installed, or EXEEXT
#  messes up make dist)
#
# EXEEXT is a pain, if you have executable having different extensions in
# different places (That's a requirement of Aubit, BTW)
# It'd be cool if automake would be willing to allow the redefinition of
# output variables, in makefiles. Instead, it issues a warning and forces
# the value pre redefinition.
# Or I could live with AC_UNSUBST'ing an output variable. Not a feature of
# Configure.
# Or maybe you could have multiple AC_OUTPUTs, and re-AC_SUBST output variables
# in between AC_OUTPUT invocations. Oh! only one invocation, at the end of the
# file.
# Well, I'll take matters into my own hands then...
# This is a bit poor, but it does the job.
# 
    if test -z "$DNT"
    then
	AC_SUBST(AUBEXT, ".4ae")
    else
	AC_SUBST(AUBEXT, ".exe")
    fi
#
# check for qt
#
m4_include([utils/qt.m4])
    AX_HAVE_QT
    if test "$have_qt" = yes
    then
	if test "$TARGET" = Darwin && test -n "$QT_DIR"
	then
	    QT_LIBS="$QT_LIBS -Wl,-rpath,\"$QT_DIR\""
	fi
	AC_SUBST(QTDEMO, qtdemo)
    fi
    AM_CONDITIONAL([BUILD_QTDEMO], [test "$have_qt" = yes])
#
# look for DB2
#
AC_CHECK_PROG(DB2VER, db2,
	     `db2level | $AWK '{ 
				for (i=1; i<=NF; i++)
				    if ($i ~/\"*SQL[[[0-9]]]+\"*$/)
				    {
					gsub("\\\"", "", $i);
					gsub("SQL", "", $i);
					printf "%6d"[,] $i; exit
				    }
				}'`)
#	     `db2level | $AWK '{ 
#				for (i=1; i<=NF; i++)
#				    if ($i ~/\"*SQL[[[0-9]]]+\"*$/)
#					{ gsub("\\"", "", $i);
#					  gsub("SQL", "", $i);
#					  print $i; exit }
#				}'`)
if test -n "$DB2VER"
then
#
# DB2PATH seems to be the default location on NT
#
    ac_sql_lib_dir=$DB2PATH
#
# if not, try DB2DIR, INSTHOME and the instance owner home directory from
# the passwd file
#
    if test -z "$ac_sql_lib_dir"
    then
	ac_sql_lib_dir=${DB2DIR:-$INSTHOME/sqllib}
    fi
    if test "$ac_sql_lib_dir" = "/sqllib" 
    then
	ac_sql_lib_dir=`$AWK -F ":" "/$DB2INSTANCE/ { print \\$6; exit }" \
	    /etc/passwd`/sqllib
    fi
    if test "$ac_sql_lib_dir" = "/sqllib" 
    then
	ac_sql_lib_dir=`ypcat passwd | $AWK -F ":" "/$DB2INSTANCE/ \
			{ print \\$6; exit }" `/sqllib
    fi
    if test "$ac_sql_lib_dir" = "/sqllib" 
    then
	$ECHO "Cannot determine DB2 instance directory"
    else
	db2so="db2cli"
	if test "$DB2VER" -ge 8000
	then
	    db2so="$db2so db2sqc"
	elif test -z "$DNT" -o "$cygstatic" != "no"
	then
	    db2so="$db2so db2sqc"
	    AC_SUBST(SQC_CC_EXTRA, '-DSQC_NEEDSFORK')
	    AC_SUBST(SQC_LD_EXTRA, '$(OSLIBADD) $(OSLINK)')
	fi
	if test -n "$ESQLVER" && test "$ESQLVER" -ge 290 -a "$ESQLVER" -lt 350
	then
	    db2so="$db2so db2esql"
	fi
	AC_SUBST(DB2SO, "$db2so")

dnl FIXME, need to check if can prep
dnl FIXME, need to check for (BINDADD and IMPLICIT_SCHEMA) or DBADM authority
	case "$TARGET" in
	  MSVC|MinGW)
	    AC_SUBST(SQLLIBDIR, `cygpath -m "$ac_sql_lib_dir"`)
	    AC_SUBST(DB2LINK, '$(CC) $(CC_SO_FLAG)')
	    AC_SUBST(DB2LIBS, '"$(SQLLIBDIR)/lib/db2api.lib"')
	    ;;
	  CYGWIN*)
	    AC_SUBST(SQLLIBDIR, `cygpath -u "$ac_sql_lib_dir"`)
	    AC_SUBST(DB2LINK, '$(top_srcdir)/tools/ldcyg')
	    AC_SUBST(DB2EXTRA, '$(top_srcdir)/libdb2.a')
	    ;;
	  *)
	    AC_SUBST(SQLLIBDIR, $ac_sql_lib_dir)
	    AC_SUBST(DB2LINK, '$(CC) $(CC_SO_FLAG) -L$(SQLLIBDIR)/lib -ldb2')
	    ;;
	esac
#	AC_SUBST(DB2IFMXINCL, "-I$ESQLINC")	#FIXME
	AC_SUBST(DB2IFMXINCL, "-DFGWSOURCE")	#FIXME
	AC_SUBST(DB2BUILDDB, sample)		#FIXME
    fi
fi
    
#
# look for solid
#
AC_CHECK_PROG(SOLIDVER, solsql, `solsql -x | $AWK '{ print $NF; exit }'`)
if test -n "$SOLIDVER"
then
    case "$TARGET" in
      CYGWIN*)
	soliddir=`cygpath -u "$(which solsql)"`
	soliddir=`dirname "$soliddir"`

dnl that's right, twice!
	AC_SUBST(SOLIDDIR, $(dirname "$soliddir"))
	AC_SUBST(SOLIDLINK, '$(top_srcdir)/tools/ldcyg')
	AC_SUBST(SOLIDEXTRA, '$(top_srcdir)/solidimpodbcu.a')
	AC_SUBST(SOLIDDLL, `ls "$SOLIDDIR"/bin/soc*.dll 2>&-`)
	soldir=`cygpath -w "$SOLIDDIR"`
	echo "set SOLDIR=$soldir" > tools/mvs/solid.bat
	cat tools/mvs/solid.bat.in >> tools/mvs/solid.bat
	;;
      MSVC)
	soliddir=`dirname "$(dirname "$(command -v solsql)")"`
	AC_SUBST(SOLIDDIR, `cygpath -m "$soliddir"`)
	AC_SUBST(SOLIDLINK, '$(CC) $(CC_SO_FLAG)')
	AC_SUBST(SOLIDLIBS, '"$(SOLIDDIR)/lib/solidimpodbcu.lib"')
	AC_SUBST(SOLIDDEFS, "-DSS_NT")
	;;
      MinGW)
	soliddir=`dirname "$(dirname "$(command -v solsql)")"`
	AC_SUBST(SOLIDDIR, `cygpath -m "$soliddir"`)
	AC_SUBST(SOLIDLINK, '$(CC) $(CC_SO_FLAG)')
	AC_SUBST(SOLIDEXTRA, '$(top_srcdir)/solidimpodbcu.a')
	soliddll=`ls "$soliddir"/bin/soc*.dll 2>/dev/null | head -n 1`
	if test -n "$soliddll"
	then
	    AC_SUBST(SOLIDDLL, `basename "$soliddll"`)
	fi
	AC_SUBST(SOLIDDEFS, "-DSS_NT")
	;;
      *)
	AC_SUBST(SOLIDDIR, $(dirname "$(dirname ""$(which solsql)"")"))
	AC_SUBST(SOLIDLINK, '$(CC) $(CC_SO_FLAG) -lpthread')
	solidso=`ls $SOLIDDIR/lib/libsocl*.so 2>&-`
	if test -n $solidso
	then
	    AC_SUBST(SOLIDEXTRA, $solidso)
	else
	    AC_SUBST(SOLIDEXTRA, '$(SOLIDDIR)/lib/solidodbcu.a')
	fi
	if test $ac_cv_sizeof_long -eq 8
	then
	    AC_SUBST(SOLIDDEFS, "-DUNIX_64BIT")
	fi
	;;
    esac
    AC_SUBST(SOLIDSO, solid)
fi

# PostgreSQL embedded SQL (ECPG) data source
AC_ARG_WITH([postgres],
    [AS_HELP_STRING([--without-postgres], [do not build the PostgreSQL data source])],
    [], [with_postgres=auto])
AC_ARG_VAR([ECPG], [PostgreSQL embedded SQL precompiler])
AC_ARG_VAR([PG_CONFIG], [PostgreSQL configuration program])
AC_SUBST([POSTGRESSO])
AC_SUBST([POSTGRES_CPPFLAGS])
AC_SUBST([POSTGRES_LIBS])
if test "$with_postgres" != no; then
    AC_PATH_PROG([PG_CONFIG], [pg_config])
    if test -n "$PG_CONFIG"; then
	postgres_bindir=`"$PG_CONFIG" --bindir | tr -d '\r'`
	AS_IF([test "$msvc" = yes], [postgres_bindir=`cygpath -u "$postgres_bindir"`])
	AC_PATH_PROG([ECPG], [ecpg], [], ["$postgres_bindir:$PATH"])
	if test -n "$ECPG"; then
	    postgres_includedir=`"$PG_CONFIG" --includedir | tr -d '\r'`
	    postgres_libdir=`"$PG_CONFIG" --libdir | tr -d '\r'`
	    if test "$msvc" = yes; then
		POSTGRES_CPPFLAGS="-I\"$postgres_includedir\""
		POSTGRES_LIBS="\"$postgres_libdir/libecpg.lib\" \"$postgres_libdir/libpgtypes.lib\" \"$postgres_libdir/libpq.lib\""
	    else
		POSTGRES_CPPFLAGS="-I$postgres_includedir"
		POSTGRES_LIBS="-L$postgres_libdir -lecpg -lpgtypes -lpq"
	    fi
	    postgres_save_CPPFLAGS=$CPPFLAGS
	    postgres_save_LDFLAGS=$LDFLAGS
	    postgres_save_LIBS=$LIBS
	    if test "$msvc" = yes; then
		# Use the compiler's search paths so SDK directories can contain spaces.
		postgres_save_INCLUDE=$INCLUDE
		postgres_save_LIB=$LIB
		export INCLUDE="$postgres_includedir;$INCLUDE"
		export LIB="$postgres_libdir;$LIB"
		LIBS="libecpg.lib libpgtypes.lib libpq.lib $LIBS"
	    else
		CPPFLAGS="$CPPFLAGS $POSTGRES_CPPFLAGS"
		AS_IF([test -n "$DNT"], [LDFLAGS="-L$postgres_bindir $LDFLAGS"])
		LIBS="$POSTGRES_LIBS $LIBS"
	    fi
	    AC_MSG_CHECKING([for PostgreSQL ECPG headers and libraries])
	    AC_LINK_IFELSE(
		[AC_LANG_PROGRAM([[#include <ecpglib.h>
#include <pgtypes_numeric.h>]],
		    [[return ECPGget_PGconn(0) != 0 ||
			     PGTYPESnumeric_new() != 0 || PQlibVersion() == 0;]])],
		[POSTGRESSO=postgres; AC_MSG_RESULT([yes])],
		[AC_MSG_RESULT([no])])
	    CPPFLAGS=$postgres_save_CPPFLAGS
	    LDFLAGS=$postgres_save_LDFLAGS
	    LIBS=$postgres_save_LIBS
	    if test "$msvc" = yes; then
		INCLUDE=$postgres_save_INCLUDE
		LIB=$postgres_save_LIB
	    fi
	fi
    fi
    if test -z "$POSTGRESSO" && test "$with_postgres" = yes; then
	AC_MSG_ERROR([PostgreSQL ECPG requires ecpg, pg_config and the PostgreSQL client development libraries])
    fi
fi

# Choose the runtime for the plain C library and its clients.
AC_ARG_ENABLE([prefer-informix],
    [AS_HELP_STRING([--prefer-informix], [prefer Informix for the plain C runtime])],
    [], [enable_prefer_informix=no])
AC_SUBST([SQSL_RUNTIME])
AC_SUBST([SQSL_RUNTIME_DEFS])
AC_SUBST([SQSL_DEFAULT_SOURCE])
AC_SUBST([SQSL_SOURCE_DIR])
AC_SUBST([IFMXTEST])
AC_SUBST([IFMX_TEST_MODULE])
AC_SUBST([POSTGRESTEST])
AC_SUBST([POSTGRES_TEST_MODULE])
AC_SUBST([SQSL_RUNTIME_CPPFLAGS])
AC_SUBST([SQSL_RUNTIME_LIBS])
AC_SUBST([SQSL_LINK_FLAGS])
AC_SUBST([SQSL_CCLD])
AC_SUBST([SQSL_CXXLD])
AS_IF([test -n "$POSTGRESSO" && test -z "$I4GLUI" &&
       { test "$enable_c4gl" = no || test -z "$A4GLUI"; } &&
       { test "$enable_prefer_informix" != yes || test -z "$ESQLVER"; }], [
    AS_IF([test -n "$A4GLUI"], [
        A4GLUI=
        AC_MSG_NOTICE([skipping Aubit 4gl because it requires the Informix runtime])
    ])
    SQSL_RUNTIME=PostgreSQL
    SQSL_DEFAULT_SOURCE=postgres
    SQSL_SOURCE_DIR=$POSTGRESSO
    SQSL_RUNTIME_CPPFLAGS="$POSTGRES_CPPFLAGS"
    AS_IF([test "$msvc" = yes], [
        SQSL_RUNTIME_LIBS="\"$postgres_libdir/libpgtypes.lib\" advapi32.lib"
    ], [
        SQSL_RUNTIME_LIBS="-L$postgres_libdir -lpgtypes -lm"
        AS_IF([test -n "$DNT" && test -f "$postgres_bindir/libpgtypes.dll"],
            [SQSL_RUNTIME_LIBS="\"$postgres_bindir/libpgtypes.dll\" -lm"])
        AC_SEARCH_LIBS([dlopen], [dl])
    ])
    SQSL_CCLD='$(CC) $(CC_LD_FLAG) $(CC_LD_STATIC) $(LD_EXTRA)'
    SQSL_CXXLD='$(CXX) $(CC_LD_FLAG) $(CC_LD_STATIC) $(LD_EXTRA)'
], [test -n "$ESQLVER$I4GLVER"], [
    SQSL_RUNTIME=Informix
    SQSL_DEFAULT_SOURCE=ifmx
    SQSL_SOURCE_DIR=$IFMXSO
    SQSL_RUNTIME_DEFS=-DUSE_INFORMIX
    SQSL_RUNTIME_CPPFLAGS="$SQSL_RUNTIME_DEFS -I$ESQLINC -DESQLVER=$ESQLVER"
    AS_IF([test "$msvc" = yes], [
        SQSL_CCLD='$(ESQL) -subsystem:console'
        SQSL_CXXLD=$SQSL_CCLD
        SQSL_LINK_FLAGS=-l
        SQSL_RUNTIME_LIBS=advapi32.lib
    ], [
        SQSL_CCLD='INFORMIXC="$(INFORMIXC) $(CC_LD_FLAG) $(CC_LD_STATIC) $(LD_EXTRA)"; export INFORMIXC; $(ESQL) $(ESQL_STATIC)'
        SQSL_CXXLD='INFORMIXC="$(CXX) $(CC_LD_FLAG) $(CC_LD_STATIC) $(LD_EXTRA)"; export INFORMIXC; $(ESQL) $(ESQL_STATIC)'
    ])
], [
    AC_MSG_ERROR([One of PostgreSQL ECPG, Informix esql, or Informix 4gl is required to build SQSL])
])
AS_IF([test -n "$IFMXSO"], [
    IFMXTEST=ifmx.sqsl
    IFMX_TEST_MODULE='fgwifmx$(DLLEXT)'
])
AS_IF([test -n "$POSTGRESSO"], [
    POSTGRESTEST=postgres.sqsl
    POSTGRES_TEST_MODULE='fgwpostgres$(DLLEXT)'
])
AC_SUBST([IFMX_CRT_DEFINE])
AC_SUBST([POSTGRES_CRT_DEFINE])
if test -n "$DNT" && test "$msvc" = no; then
    AC_CHECK_PROG([OBJDUMP], [objdump], [objdump])
    if test -n "$OBJDUMP"; then
	sqsl_detect_crt() {
	    "$OBJDUMP" -p "$1" 2>/dev/null | $AWK '
		/DLL Name:/ {
		    d = tolower($NF)
		    if (d ~ /^api-ms-win-crt-heap-/) { print "ucrtbase.dll"; exit }
		    if (d ~ /^(ucrtbase|msvcr)[[0-9d]]*\.dll$/) { print d; exit }
		}'
	}
	if test -n "$POSTGRESSO" && test -f "$postgres_bindir/libecpg.dll"; then
	    pg_crt=`sqsl_detect_crt "$postgres_bindir/libecpg.dll"`
	    AS_IF([test -n "$pg_crt"],
		[POSTGRES_CRT_DEFINE="-DFGW_VENDOR_CRT=$pg_crt"])
	fi
	if test -n "$IFMXSO"; then
	    for ifmx_dll in "$INFORMIXDIR"/bin/isqlt*.dll "$INFORMIXDIR"/bin/iclit*.dll; do
		if test -f "$ifmx_dll"; then
		    ifmx_crt=`sqsl_detect_crt "$ifmx_dll"`
		    AS_IF([test -n "$ifmx_crt"],
			[IFMX_CRT_DEFINE="-DFGW_VENDOR_CRT=$ifmx_crt"])
		    break
		fi
	    done
	fi
    fi
fi
AC_SUBST([SQSL_SOURCE_MODULE], ["fgw${SQSL_DEFAULT_SOURCE}${DLLEXT}"])
AC_MSG_NOTICE([using $SQSL_RUNTIME for the plain C runtime])

# look for libcouchbase (>= 3.0)
AC_ARG_WITH([couchbase],
    [AS_HELP_STRING([--with-couchbase=DIR], [Couchbase C SDK (>= 3.0) installation prefix])],
    [CBDIR="$withval"],
    [test -z "$CBDIR" && CBDIR=""])
AC_MSG_CHECKING(for a couchbase library)

AC_SUBST([CBSO], [""])
AC_SUBST([CBLIBDIR], [""])
AC_SUBST([CBINCLDIR], [""])
AC_SUBST([CBLIBS], [""])

if test "$CBDIR" != "no"; then
    cb_search=""
    if test -n "$CBDIR" && test "$CBDIR" != "yes"; then
	for cb_d in "$CBDIR/lib" "$CBDIR/lib64" "$CBDIR/bin"; do
	    test -d "$cb_d" && cb_search="$cb_search '$cb_d'"
	done
    else
	case "$TARGET" in
	  MSVC|MinGW|CYGWIN*)
	    for cb_d in /usr/lib /usr/lib64 /usr/local/lib /usr/local/lib64 \
			/usr/bin /usr/local/bin \
			"/cygdrive/c/Program Files/libcouchbase/lib" \
			"/cygdrive/c/Program Files/libcouchbase/bin" \
			"/c/Program Files/libcouchbase/lib" \
			"/c/Program Files/libcouchbase/bin" \
			"/c/libcouchbase/lib" "/c/libcouchbase/bin"; do
		test -d "$cb_d" && cb_search="$cb_search '$cb_d'"
	    done
	    ;;
	  *)
	    for cb_d in /usr/lib /usr/lib64 /usr/local/lib /usr/local/lib64 \
			/opt/homebrew/lib /opt/homebrew/opt/libcouchbase/lib \
			/usr/local/opt/libcouchbase/lib; do
		test -d "$cb_d" && cb_search="$cb_search '$cb_d'"
	    done
	    ;;
	esac
    fi
    cat << 'EOF' > conftest_cb.c
#include <libcouchbase/couchbase.h>
#if !defined(LCB_VERSION) || LCB_VERSION < 0x030000
#error libcouchbase 3.0 or newer required
#endif
int main(void) { lcb_CMDQUERY *c = 0; return lcb_cmdquery_create(&c) != 0; }
EOF
    cb_candidates=""
    if test -n "$cb_search"; then
	case "$TARGET" in
	  MSVC)
	    cb_candidates=`eval find $cb_search '\(' -type f -o -type l '\)' -name libcouchbase.lib -print 2>/dev/null`
	    ;;
	  MinGW|CYGWIN*)
	    cb_candidates=`eval find $cb_search '\(' -type f -o -type l '\)' '\(' -name libcouchbase.dll.a -o -name libcouchbase.a -o -name libcouchbase.dll -o -name libcouchbase.lib '\)' -print 2>/dev/null`
	    ;;
	  *)
	    cb_candidates=`eval find $cb_search '\(' -type f -o -type l '\)' '\(' -name libcouchbase.so -o -name 'libcouchbase.so.*' -o -name libcouchbase.dylib -o -name 'libcouchbase.*.dylib' '\)' -print 2>/dev/null`
	    ;;
	esac
    fi
    cb_found=no
    while IFS= read -r l; do
	test -n "$l" || continue
	cb_libdir=`dirname "$l"`
	cb_incldir=`dirname "$cb_libdir"`/include
	cb_lib_arg="$l"
	cb_inc_arg="$cb_incldir"
	case "$TARGET" in
	  MSVC)
	    cb_libdir=`cygpath -m "$cb_libdir"`
	    cb_incldir=`cygpath -m "$cb_incldir"`
	    cb_lib_arg=`cygpath -m "$l"`
	    cb_inc_arg="$cb_incldir"
	    if $CC -nologo -I"$cb_inc_arg" conftest_cb.c "$cb_lib_arg" -Fe:conftest_cb.exe >/dev/null 2>&1; then
		cb_found=yes
		CBSO=cb
		CBLIBDIR="$cb_libdir"
		CBINCLDIR="$cb_incldir"
		CBLIBS="\"$cb_lib_arg\""
		break
	    fi
	    ;;
	  MinGW|CYGWIN*)
	    if test "$TARGET" = "MinGW"; then
		cb_libdir=`cygpath -m "$cb_libdir"`
		cb_incldir=`cygpath -m "$cb_incldir"`
		cb_lib_arg=`cygpath -m "$l"`
		cb_inc_arg="$cb_incldir"
	    fi
	    if $CC -I"$cb_inc_arg" conftest_cb.c "$cb_lib_arg" -o conftest_cb.exe >/dev/null 2>&1; then
		cb_found=yes
		CBSO=cb
		CBLIBDIR="$cb_libdir"
		CBINCLDIR="$cb_incldir"
		CBLIBS="\"$cb_lib_arg\""
		break
	    fi
	    ;;
	  *)
	    if $CC -I"$cb_inc_arg" conftest_cb.c "$cb_lib_arg" -o conftest_cb >/dev/null 2>&1; then
		cb_found=yes
		CBSO=cb
		CBLIBDIR="$cb_libdir"
		CBINCLDIR="$cb_incldir"
		CBLIBS="-L\"$cb_libdir\" -Wl,-rpath,\"$cb_libdir\" -lcouchbase"
		break
	    fi
	    ;;
	esac
    done <<EOF
$cb_candidates
EOF
    rm -f conftest_cb.c conftest_cb.obj conftest_cb.exe conftest_cb
fi
if test -z "$CBSO"; then
    AC_MSG_RESULT(no)
else
    AC_MSG_RESULT([$CBLIBDIR])
fi

# look for MySQL / MariaDB C client library
AC_ARG_WITH([mysql],
    [AS_HELP_STRING([--with-mysql=DIR], [MySQL or MariaDB client SDK installation prefix])],
    [MYSQLDIR="$withval"],
    [test -z "$MYSQLDIR" && MYSQLDIR=""])
AC_MSG_CHECKING(for a MySQL/MariaDB client library)

AC_SUBST([MYSQLSO], [""])
AC_SUBST([MYSQLCFLAGS], [""])
AC_SUBST([MYSQLLIBS], [""])

if test "$MYSQLDIR" != "no"; then
    mysql_cfg=""
    mysql_cflags=""
    mysql_libs=""
    mysql_desc=""
    if test -n "$MYSQLDIR" && test "$MYSQLDIR" != "yes"; then
	for cfg in "$MYSQLDIR/bin/mariadb_config" "$MYSQLDIR/bin/mysql_config"; do
	    if test -x "$cfg"; then
		mysql_cfg="$cfg"
		break
	    fi
	done
    else
	for cfg in mariadb_config mysql_config; do
	    if command -v "$cfg" >/dev/null 2>&1; then
		mysql_cfg="$cfg"
		break
	    fi
	done
    fi
    cat > conftest_mysql.c <<'EOF'
#include <mysql.h>
int main(void) {
    return mysql_init(0) == 0 ? 0 : 0;
}
EOF
    if test -n "$mysql_cfg"; then
	mysql_cflags=`"$mysql_cfg" --cflags 2>/dev/null`
	mysql_libs=`"$mysql_cfg" --libs 2>/dev/null`
	if test -n "$mysql_libs"; then
	    if $CC $mysql_cflags conftest_mysql.c $mysql_libs -o conftest_mysql >/dev/null 2>&1; then
		MYSQLSO=mysql
		MYSQLCFLAGS="$mysql_cflags"
		MYSQLLIBS="$mysql_libs"
		mysql_desc="$mysql_cfg"
	    fi
	fi
    fi
    if test -z "$MYSQLSO"; then
	mysql_inc_dirs=""
	mysql_lib_dirs=""
	if test -n "$MYSQLDIR" && test "$MYSQLDIR" != "yes"; then
	    mysql_inc_dirs="$MYSQLDIR/include/mariadb $MYSQLDIR/include/mysql $MYSQLDIR/include"
	    mysql_lib_dirs="$MYSQLDIR/lib64 $MYSQLDIR/lib"
	else
	    mysql_inc_dirs="/usr/include/mariadb /usr/include/mysql /usr/local/include/mariadb /usr/local/include/mysql"
	    mysql_lib_dirs="/usr/lib64 /usr/lib /usr/local/lib64 /usr/local/lib"
	fi
	for inc in $mysql_inc_dirs; do
	    test -f "$inc/mysql.h" || continue
	    for lib in $mysql_lib_dirs; do
		for lflag in -lmariadb -lmysqlclient; do
		    try_cflags="-I$inc"
		    try_libs="-L$lib $lflag"
		    if $CC $try_cflags conftest_mysql.c $try_libs -o conftest_mysql >/dev/null 2>&1; then
			MYSQLSO=mysql
			MYSQLCFLAGS="$try_cflags"
			MYSQLLIBS="$try_libs"
			mysql_desc="$lib ($lflag)"
			break 3
		    fi
		done
	    done
	done
    fi
    rm -f conftest_mysql.c conftest_mysql.obj conftest_mysql.exe conftest_mysql
fi
if test -z "$MYSQLSO"; then
    AC_MSG_RESULT(no)
else
    AC_MSG_RESULT([$mysql_desc])
fi


# Here's the thing - i4gl and aubit4gl share source files with sqsl
# and it would be nice that changes to one side get reflected to
# the others, but
# - git doesn't do hard links, hence we need symlinks
# - automake does not like links at all: for starters it calls tar
# with the -h flag, and even playing with the am__tar* macros doesn't
# really help as make dist under the covers uses the distdir target,
# which builds a new wholy dereference installation source for make dist
# to play with.
# There's a rationale to this - the target OS may not support symlinks at
# all, and having straight files is a much safer bet.
# Hence, enter the hack - we list all our links in a nice space delimited
# here document and have configure reinstate them.
# We probably shouldn't include this in the configure script, but I think
# this is better than distributing an extra file, in that we don't have to
# check for file format correctness.
# amend as necessary

# older Aubit stuff (messages and forms) seems unhappy to deal with links
# on windows, so linking is not enabled on windows.
# Tough!
case "$TARGET" in
  CYGWIN*)
    ;;
  Windows_NT|MSVC|MinGW)
    ;;
  *)
    AC_MSG_CHECKING(needed symlinks)
    result="done"
    while read d s <&3
    do
	test -n "$d" && test -n "$s" || continue
	if test ! -h "$s"
	then
	    # Create the new link before replacing the original file.
	    link="$s.link.$$"
	    if ! ln -s "$d" "$link"
	    then
		result="linking error"
		break
	    fi
	    if ! mv -f "$link" "$s"
	    then
		rm -f "$link"
		result="linking error"
		break
	    fi
	fi
    done 3<<!
m4_include([linkslist])
!
    AC_MSG_RESULT($result)
    ;;
esac

# Use the same DLL search order for the PostgreSQL driver and executables.
AS_IF([test -n "$POSTGRESSO" && test -n "$DNT" && test "$msvc" = no],
      [LDFLAGS="-L$postgres_bindir $LDFLAGS"])

AC_OUTPUT(Makefile cli/Makefile sqsl/Makefile
	  i4gldemo/Makefile i4gl/Makefile 
	  aubitdemo/Makefile aubit4gl/Makefile
	  qtdemo/Makefile
	  ifmx/Makefile ifmx4/Makefile postgres/Makefile
	  db2sqc/Makefile db2cli/Makefile db2esql/Makefile
	  solid/Makefile net/Makefile ipc/Makefile
	  cb/Makefile mysql/Makefile json/Makefile
	  oslib/Makefile doc/Makefile demo/Makefile
	  test/Makefile
	  tools/Makefile tools/mvs/Makefile
)
