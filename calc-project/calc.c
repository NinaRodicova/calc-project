#include "calc.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <libintl.h>

/**
 * @file calc.c
 * @brief Implementation of the calc expression evaluator.
 */

#define _(STRING) gettext(STRING)

/**
 * @brief Free an expression chain.
 * @param expr Expression to free (may be NULL).
 */
static void
destroy(struct expr *expr) {
    if (!expr) return;
    if (expr->op != OP_VAL)
        destroy(expr->next);
    free(expr);
}

/**
 * @brief Parse an unsigned integer at position @p *pos.
 * @param s    Input string.
 * @param pos  In/out cursor position.
 * @param val  Output: parsed value.
 * @return 0 on success, -1 if no digit at cursor.
 */
static int
parse_n(const char *s, int *pos, unsigned int *val) {
    if (!s || !pos || !val) return -1;
    int i = *pos;
    if (!isdigit((unsigned char)s[i]))
        return -1;

    unsigned int value = 0;
    while (isdigit((unsigned char)s[i])) {
        value = value * 10 + (s[i] - '0');
        i++;
    }
    *pos = i;
    *val = value;
    return 0;
}

/**
 * @brief Parse an expression into @p expr.
 * @param expr_str  Input string.
 * @param pos       In/out cursor position.
 * @param expr      Output expression node.
 * @param buf_err   Output error message buffer (>= 64 bytes).
 * @return 0 on success, -1 on error.
 */
static int
parse(char *expr_str, int *pos, struct expr* expr, char *buf_err) {
	unsigned int val;
	if (!pos || !expr_str || !expr) {
		snprintf(buf_err, 64, "%s", _("null pointer"));
		return -1;
	}
	while (expr_str[*pos] == ' ')
		(*pos)++;
	if (expr_str[*pos] == '\0') {
		snprintf(buf_err, 64, "%s", _("unexpected end"));
		return -1;
	}
	if (parse_n(expr_str, pos, &val) != 0) {
		snprintf(buf_err, 64, _("expected digit but got '%c'"),
		         expr_str[*pos]);
		return -1;
	}
	while (expr_str[*pos] == ' ')
		(*pos)++;
	if (expr_str[*pos] == '\0') {
		expr->op = OP_VAL;
		expr->val = val;
		expr->next = 0;
		return 0;
	}
	if (expr_str[*pos] != '+' && expr_str[*pos] != '-') {
		snprintf(buf_err, 64, _("expected '+' or '-' but got '%c'"),
		         expr_str[*pos]);
		return -1;
	}
	enum op op;
	if (expr_str[*pos] == '+')
		op = OP_ADD;
	else
		op = OP_SUB;
	(*pos)++;
	while (expr_str[*pos] == ' ')
		(*pos)++;
	if (expr_str[*pos] == '\0') {
		snprintf(buf_err, 64, "%s", _("unexpected end"));
		return -1;
	}
	struct expr *next = malloc(sizeof(struct expr));
	if (parse(expr_str, pos, next, buf_err) != 0) {
		return -1;
	}
	while (expr_str[*pos] == ' ')
		(*pos)++;
	if (expr_str[*pos] != '\0') {
		snprintf(buf_err, 64, _("expected end but got '%c'"), expr_str[*pos]);
		destroy(next);
		return -1;
	}
	expr->op = op;
	expr->val = val;
	expr->next = next;
	return 0;
}

/**
 * @brief Evaluate a parsed expression chain.
 * @param expr  Parsed expression (OP_VAL node).
 * @return Result of evaluation.
 */
static int
calc (struct expr *expr) {
	unsigned int res = expr->val;
	while (expr->next) {
		enum op op = expr->op;
		expr = expr->next;
		if (op == OP_ADD)
			res += expr->val;
		else
			res -= expr->val;
	}
	return res;
}

int
execute(char *s, unsigned int *res, char *buf_err) {
	struct expr *expr = malloc(sizeof(struct expr));
	int pos = 0;
	if (parse(s, &pos, expr, buf_err) != 0) {
		free(expr);
		return -1;
	}
	*res = calc(expr);
	destroy(expr);
	return 0;
}
