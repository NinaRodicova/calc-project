#include <stdio.h>
#include <stdlib.h>
#include <readline/readline.h>
#include <readline/history.h>
#include <argp.h>
#include <libintl.h>
#include <locale.h>
#include "calc.h"

#define _(STRING) gettext(STRING)
#define N_(STRING) (STRING)

/**
 * @file shell.c
 * @brief Interactive calculator front-end.
 */

const char *argp_program_version = "calc-project 1.0";
const char *argp_program_bug_address = "<nrodicova@gmail.com>";

static struct argp_option options[] = {
    { 0 }
};

struct arguments { int dummy; };

static error_t
parse_opt(int key, char *arg, struct argp_state *state) {
    (void)arg; (void)state;
    switch (key) {
        case ARGP_KEY_END:
            break;
        default:
            return ARGP_ERR_UNKNOWN;
    }
    return 0;
}

static struct argp argp = {
    options, parse_opt,
    "",
    N_("calc-project -- an interactive integer expression calculator.\n"
       "Reads expressions like '1 + 2 - 3' from stdin and prints the result."),
    NULL, NULL, PACKAGE
};

int
main(int argc, char *argv[]) {
    setlocale(LC_ALL, "");
    bindtextdomain(PACKAGE, LOCALEDIR);
    textdomain(PACKAGE);

    struct arguments args;
    argp_parse(&argp, argc, argv, 0, 0, &args);

    char *line;
    while ((line = readline("> ")) != NULL) {
        if (*line == '\0') {
            free(line);
            continue;
        }
        add_history(line);

        unsigned int res = 0;
        char buf_err[64];
        if (execute(line, &res, buf_err) == 0)
            printf("%u\n", res);
        else
            printf(_("Error during parsing: %s\n"), buf_err);

        free(line);
    }
    return 0;
}
