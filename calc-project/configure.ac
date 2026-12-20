AC_INIT([calc-project], [1.0])
AC_CONFIG_MACRO_DIRS([m4])
AM_INIT_AUTOMAKE([-Wall foreign])
AM_MISSING_PROG([HELP2MAN], [help2man])
AC_PROG_CC
AM_PROG_AR

AC_SEARCH_LIBS([readline], [readline], [],
               [AC_MSG_ERROR([readline library not found])])
AC_CHECK_HEADERS([readline/readline.h], [],
                 [AC_MSG_ERROR([readline header not found])])

LT_INIT

AM_GNU_GETTEXT([external])
AM_GNU_GETTEXT_REQUIRE_VERSION([0.19])

AC_CHECK_LIB([check], [suite_create], [CHECK_LIBS="-lcheck"],
             [AC_MSG_ERROR([check library not found])])
AC_CHECK_HEADERS([check.h], [],
                 [AC_MSG_ERROR([check header not found])])
AC_SUBST([CHECK_LIBS])

DX_INIT_DOXYGEN([calc-project], [Doxyfile], [doxygen-doc])
AC_CONFIG_FILES([Makefile po/Makefile.in Doxyfile])
AC_OUTPUT
