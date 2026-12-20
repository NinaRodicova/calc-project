Name: calc-project
Version: 1.0
Release: alt1
Summary: Interactive integer expression calculator and library
License: GPL-3.0-or-later
Group: Development/Other
Url: https://github.com/NinaRodicova/calc-project

Source: %name-%version.tar.gz

BuildRequires(pre): rpm-build-licenses
BuildRequires: libreadline-devel
BuildRequires: gettext-devel
BuildRequires: libtool
BuildRequires: check-devel
BuildRequires: autoconf
BuildRequires: automake
BuildRequires: help2man
BuildRequires: doxygen
BuildRequires: graphviz
BuildRequires: autoconf-archive

%description
calc-project is a small C library and an interactive shell for
evaluating integer expressions.  Expressions consist of non-negative
integers, '+' and '-' operators, and may contain spaces.

%package devel
Summary: Development files for calc-project
License: GPL-3.0-or-later
Group: Development/Other
Requires: %name = %version-%release

%description devel
Development files (headers, libraries, documentation) for calc-project.

%prep
%setup -q

%build
%autoreconf
%configure
%make_build

%install
%make_install

%check
%make_build check

%files
%_bindir/shell
%_libdir/libcalc.so.*
%_datadir/locale/*/LC_MESSAGES/calc-project.mo

%files devel
%_libdir/libcalc.so
%_libdir/libcalc.a
%_libdir/libcalc.la
%_includedir/calc.h
%_mandir/man1/shell.1*
%_docdir/%name/html/

%changelog
* Tue Dec 20 2026 Nina <nrodicova@gmail.com> 1.0-alt1
- Initial build
