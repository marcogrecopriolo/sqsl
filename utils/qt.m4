# ===========================================================================
#        https://www.gnu.org/software/autoconf-archive/ax_have_qt.html
# ===========================================================================
#
# SYNOPSIS
#
#   AX_HAVE_QT
#
# DESCRIPTION
#
#   Searches $PATH and queries qmake for Qt include files, libraries and Qt
#   binary utilities. The macro only supports Qt5 or later.
#
#   The following shell variable is set to either "yes" or "no":
#
#     have_qt
#
#   Additionally, the following variables are exported:
#
#     QT_CXXFLAGS
#     QT_LIBS
#     QT_MOC
#     QT_UIC
#     QT_RCC
#     QT_LRELEASE
#     QT_LUPDATE
#     QT_DIR
#
#   which respectively contain an "-I" flag pointing to the Qt include
#   directory, link flags necessary to link with Qt and X, the full path to
#   the meta object compiler and the user interface compiler both, and
#   finally the variable QTDIR as Qt likes to see it defined.
#
#   Example lines for Makefile.in:
#
#     CXXFLAGS = @QT_CXXFLAGS@
#     MOC      = @QT_MOC@
#
#   After the variables have been set, a trial compile and link is performed
#   to check the correct functioning of the meta object compiler. This test
#   may fail when the different detected elements stem from different
#   releases of the Qt framework. In that case, an error message is emitted
#   and configure stops.
#
#   No common variables such as $LIBS or $CFLAGS are polluted.
#
# LICENSE
#
#   Copyright (c) 2008 Bastiaan Veelo <Bastiaan@Veelo.net>
#   Copyright (c) 2014 Alex Henrie <alexhenrie24@gmail.com>
#
#   Copying and distribution of this file, with or without modification, are
#   permitted in any medium without royalty provided the copyright notice
#   and this notice are preserved. This file is offered as-is, without any
#   warranty.

AC_DEFUN([AX_HAVE_QT],
[
  AC_REQUIRE([AC_PROG_CXX])
  AC_REQUIRE([AC_PATH_X])
  AC_REQUIRE([AC_PATH_XTRA])
  AC_ARG_VAR([QMAKE], [Qt 5 or Qt 6 qmake executable])
  AC_MSG_CHECKING(for Qt)
  have_qt=no
  QT_CXXFLAGS=
  QT_DIR=
  QT_LIBS=
  QT_LIB_PATH=
  QT_UIC=
  QT_MOC=
  QT_RCC=
  QT_LRELEASE=
  QT_LUPDATE=

  if test -z "$QMAKE"; then
    qt_qmake6=
    for qt_candidate in qmake qmake-qt5 qmake5 qmake-qt6 qmake6; do
      qt_candidate_path=$(command -v "$qt_candidate" 2>/dev/null) || continue
      if test "$msvc" = yes; then
        case $("$qt_candidate_path" -query QMAKE_XSPEC 2>/dev/null) in
          win32-msvc*) ;;
          *) continue ;;
        esac
      fi
      qt_candidate_version=$("$qt_candidate_path" -query QT_VERSION 2>/dev/null) || continue
      case "$qt_candidate_version" in
        5.*) QMAKE=$qt_candidate_path; break ;;
        6.*) test -n "$qt_qmake6" || qt_qmake6=$qt_candidate_path ;;
      esac
    done
    test -n "$QMAKE" || QMAKE=$qt_qmake6
  fi

  qt_tool_ext=
  if test "$msvc" = yes; then
    qt_tool_ext=.exe
  fi
  qt_find_tool ()
  {
    for qt_tooldir in "$qt_host_libexecs" "$qt_host_bins"; do
      if test -n "$qt_tooldir" && test -x "$qt_tooldir/[$]1$qt_tool_ext"; then
        printf '%s\n' "$qt_tooldir/[$]1$qt_tool_ext"
        return 0
      fi
    done
    return 1
  }

  if test -n "$QMAKE"; then
    qt_version=$("$QMAKE" -query QT_VERSION 2>/dev/null | tr -d '\r')
    if test "$msvc" = yes; then
      case $("$QMAKE" -query QMAKE_XSPEC 2>/dev/null) in
        win32-msvc*) ;;
        *) qt_version= ;;
      esac
    fi
    case "$qt_version" in
      5.*|6.*)
        qt_host_libexecs=$("$QMAKE" -query QT_HOST_LIBEXECS 2>/dev/null | tr -d '\r')
        qt_host_bins=$("$QMAKE" -query QT_HOST_BINS 2>/dev/null | tr -d '\r')
        QT_MOC=$(qt_find_tool moc)
        QT_UIC=$(qt_find_tool uic)
        QT_RCC=$(qt_find_tool rcc)
        QT_LRELEASE=$(qt_find_tool lrelease)
        QT_LUPDATE=$(qt_find_tool lupdate)
        QT_DIR=$("$QMAKE" -query QT_INSTALL_LIBS 2>/dev/null | tr -d '\r')
        if test -n "$QT_MOC" && test -n "$QT_UIC" && test -n "$QT_RCC" &&
           am_have_qt_dir=$(mktemp -d); then
          am_have_qt_pro="$am_have_qt_dir/test.pro"
          am_have_qt_makefile="$am_have_qt_dir/Makefile"
          cat > "$am_have_qt_pro" <<'EOF'
win32 {
    CONFIG -= debug_and_release
    CONFIG += release
}
mingw {
    CONFIG += no_fixpath
    QMAKE_DIR_SEP = /
}
QT += widgets
win32-msvc* {
    CONFIG += no_fixpath
    sqsl_cxxflags.commands = @echo $(CXXFLAGS) $(INCPATH)
    sqsl_libs.commands = @echo $(LIBS)
} else {
    sqsl_cxxflags.commands = @$(info $(CXXFLAGS) $(INCPATH)) :
    sqsl_libs.commands = @$(info $(LIBS)) :
}
QMAKE_EXTRA_TARGETS += sqsl_cxxflags sqsl_libs
EOF
          if (cd "$am_have_qt_dir" && "$QMAKE" test.pro -o Makefile) >&AS_MESSAGE_LOG_FD 2>&1; then
            if test "$msvc" = yes; then
              if QT_CXXFLAGS=$(cd "$am_have_qt_dir" && MAKEFLAGS= nmake -nologo sqsl_cxxflags 2>&AS_MESSAGE_LOG_FD) &&
                 QT_LIBS=$(cd "$am_have_qt_dir" && MAKEFLAGS= nmake -nologo sqsl_libs 2>&AS_MESSAGE_LOG_FD); then
                QT_CXXFLAGS=$(printf '%s' "$QT_CXXFLAGS" | tr -d '\r' | tr '\\' /)
                QT_LIBS=$(printf '%s' "$QT_LIBS" | tr -d '\r' | tr '\\' /)
                # Pass library directories through LIB so paths with spaces reach the linker intact.
                qt_libpath_pattern='/LIBPATH:("@<:@^"@:>@*"|@<:@^ @:>@+)'
                QT_LIB_PATH=$(printf '%s\n' "$QT_LIBS" | $AWK -v pattern="$qt_libpath_pattern" '
                  { while (match([$]0, pattern)) {
                      dir = substr([$]0, RSTART + 9, RLENGTH - 9)
                      gsub(/"/, "", dir)
                      printf "%s;", dir
                      [$]0 = substr([$]0, RSTART + RLENGTH)
                  } }')
                QT_LIBS=$(printf '%s\n' "$QT_LIBS" | sed -E "s@$qt_libpath_pattern@@g")
                test -n "$QT_CXXFLAGS" && test -n "$QT_LIBS" && have_qt=yes
              fi
            elif QT_CXXFLAGS=$(cd "$am_have_qt_dir" && make -s -f "$am_have_qt_makefile" sqsl_cxxflags) &&
                 QT_LIBS=$(cd "$am_have_qt_dir" && make -s -f "$am_have_qt_makefile" sqsl_libs) &&
                 test -n "$QT_CXXFLAGS" && test -n "$QT_LIBS"; then
              if test "$TARGET" = MinGW; then
                qt_bin_dir=$("$QMAKE" -query QT_INSTALL_BINS 2>/dev/null | tr -d '\r' | tr '\\' /)
                # Prefer the DLLs from this Qt kit and keep archives such as qtmain.
                QT_LIBS=$(
                  eval "set -- $QT_LIBS"
                  for qt_lib; do
                    qt_module=${qt_lib##*/}
                    qt_module=${qt_module#lib}
                    case "$qt_module" in
                      (Qt"${qt_version%%.*}"*.a)
                        qt_module=${qt_module%.a}
                        qt_dll="$qt_bin_dir/${qt_module%.dll}.dll"
                        if test -n "$qt_bin_dir" && test -f "$qt_dll"; then
                          qt_lib=$qt_dll
                        fi
                        ;;
                    esac
                    printf "'%s' " "$(printf '%s' "$qt_lib" | sed "s/'/'\"'\"'/g")"
                  done
                )
              fi
              have_qt=yes
            fi
          fi
          rm -f "$am_have_qt_pro" "$am_have_qt_makefile" "$am_have_qt_dir/.qmake.stash"
          rmdir "$am_have_qt_dir"
        fi
        ;;
    esac
  fi

  if test "$have_qt" = yes; then
    AC_MSG_RESULT([yes ($QMAKE, Qt $qt_version)])
  else
    AC_MSG_RESULT([no])
  fi
  AC_SUBST(QT_CXXFLAGS)
  AC_SUBST(QT_DIR)
  AC_SUBST(QT_LIBS)
  AC_SUBST(QT_LIB_PATH)
  AC_SUBST(QT_UIC)
  AC_SUBST(QT_MOC)
  AC_SUBST(QT_RCC)
  AC_SUBST(QT_LRELEASE)
  AC_SUBST(QT_LUPDATE)
  #### Being paranoid:
  if test x"$have_qt" = xyes; then
    AC_LANG_PUSH([C++])
    AC_MSG_CHECKING(correct functioning of Qt installation)
    AC_CACHE_VAL(ax_cv_qt_test_result,
    [
      cat > ax_qt_test.h << EOF
#include <qobject.h>
class Test : public QObject
{
Q_OBJECT
public:
  Test() {}
  ~Test() {}
public slots:
  void receive() {}
signals:
  void send();
};
EOF
      cat > ax_qt_main.$ac_ext << EOF
#include "ax_qt_test.h"
#include <qapplication.h>
int main( int argc, char **argv )
{
  QApplication app( argc, argv );
  Test t;
  QObject::connect( &t, SIGNAL(send()), &t, SLOT(receive()) );
}
EOF
      ax_cv_qt_test_result="failure"
      ax_try_1="\"$QT_MOC\" ax_qt_test.h -o moc_ax_qt_test.$ac_ext >/dev/null"
      AC_TRY_EVAL(ax_try_1)
      if test x"$ac_status" != x0; then
        echo "$ax_err_1" >&AS_MESSAGE_LOG_FD
        echo "configure: could not run $QT_MOC on:" >&AS_MESSAGE_LOG_FD
        cat ax_qt_test.h >&AS_MESSAGE_LOG_FD
      else
        ax_try_2="$CXX $QT_CXXFLAGS -c $CXXFLAGS -o moc_ax_qt_test.$ac_objext moc_ax_qt_test.$ac_ext >&AS_MESSAGE_LOG_FD"
        AC_TRY_EVAL(ax_try_2)
        if test x"$ac_status" != x0; then
          echo "$ax_err_2" >&AS_MESSAGE_LOG_FD
          echo "configure: could not compile:" >&AS_MESSAGE_LOG_FD
          cat moc_ax_qt_test.$ac_ext >&AS_MESSAGE_LOG_FD
        else
          ax_try_3="$CXX $QT_CXXFLAGS -c $CXXFLAGS -o ax_qt_main.$ac_objext ax_qt_main.$ac_ext >&AS_MESSAGE_LOG_FD"
          AC_TRY_EVAL(ax_try_3)
          if test x"$ac_status" != x0; then
            echo "$ax_err_3" >&AS_MESSAGE_LOG_FD
            echo "configure: could not compile:" >&AS_MESSAGE_LOG_FD
            cat ax_qt_main.$ac_ext >&AS_MESSAGE_LOG_FD
          else
            ax_try_4="$CXX -o ax_qt_main ax_qt_main.$ac_objext moc_ax_qt_test.$ac_objext $QT_LIBS $LIBS >/dev/null"
            if test -n "$QT_LIB_PATH"; then
              ax_try_4="LIB=\"$QT_LIB_PATH\$LIB\" $ax_try_4"
            fi
            AS_ECHO(["$as_me:${as_lineno-$LINENO}: $ax_try_4"]) >&AS_MESSAGE_LOG_FD
            (eval "$ax_try_4") 2>&AS_MESSAGE_LOG_FD
            ac_status=$?
            AS_ECHO(["$as_me:${as_lineno-$LINENO}: \$? = $ac_status"]) >&AS_MESSAGE_LOG_FD
            if test x"$ac_status" != x0; then
              echo "$ax_err_4" >&AS_MESSAGE_LOG_FD
            else
              ax_cv_qt_test_result="success"
            fi
          fi
        fi
      fi
    ])dnl AC_CACHE_VAL ax_cv_qt_test_result
    AC_MSG_RESULT([$ax_cv_qt_test_result])
    if test x"$ax_cv_qt_test_result" = "xfailure"; then
      AC_MSG_RESULT([Failed to find matching components of a complete
                  Qt installation. Try using more options,
                  see ./configure --help.])
      have_qt=no
    fi
    rm -f ax_qt_test.h moc_ax_qt_test.$ac_ext moc_ax_qt_test.$ac_objext \
          ax_qt_main.$ac_ext ax_qt_main.$ac_objext ax_qt_main$EXEEXT
    AC_LANG_POP([C++])
  fi
])
