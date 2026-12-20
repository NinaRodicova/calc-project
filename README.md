# calc-project

Link: https://github.com/NinaRodicova/calc-project

An interactive integer expression calculator and a small C library for
evaluating expressions made of non-negative integers, `+` and `-`
operators, and spaces.

## Features

- Shared library `libcalc` with a single public entry point `execute()`
- Interactive command-line front-end `shell` (readline-based)
- Localization (English and Russian) via gettext
- Unit tests using Check
- API documentation generated with Doxygen
- `--help` and a generated man page (argp + help2man)
- ALT Linux packaging infrastructure (`.gear/` + spec file)

## Building

Dependencies: `gcc`, `autoconf`, `automake`, `libtool`, `gettext`,
`libreadline-devel`, `check-devel`, `help2man`, `doxygen`, `graphviz`,
`autoconf-archive`.

```sh
autoreconf -fi
./configure --prefix=$HOME/.local
make
make check
make install
