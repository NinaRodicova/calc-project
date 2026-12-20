ACLOCAL_AMFLAGS = -I m4
SUBDIRS = po

lib_LTLIBRARIES = libcalc.la
libcalc_la_SOURCES = calc.c
include_HEADERS = calc.h
libcalc_la_LDFLAGS = -version-info 1:0:0

bin_PROGRAMS = shell
shell_SOURCES = shell.c
shell_LDADD = libcalc.la
shell_CPPFLAGS = -I$(srcdir) -DLOCALEDIR=\"$(localedir)\"

check_PROGRAMS = test_calc
test_calc_SOURCES = tests/test_calc.c
test_calc_CPPFLAGS = -I$(srcdir)
test_calc_LDFLAGS = -no-install
test_calc_LDADD = libcalc.la $(CHECK_LIBS) $(LIBINTL)

TESTS = test_calc
AM_CFLAGS = --coverage
AM_LDFLAGS = --coverage
@DX_RULES@
all-local: doxygen-doc
man1_MANS = shell.1

shell.1: shell$(EXEEXT)
	$(HELP2MAN) --output=$@ --no-info ./shell$(EXEEXT)

CLEANFILES = shell.1
