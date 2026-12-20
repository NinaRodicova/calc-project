/**
 * @file calc.h
 * @brief Public interface of the calc expression evaluator.
 *
 * The library evaluates integer expressions built from non-negative
 * integers, '+' and '-' operators, and optional spaces.
 */

/**
 * @brief Types of expression node.
 */
enum op {
    OP_VAL, /**< Value node (leaf). */
    OP_ADD, /**< Operator '+'. */
    OP_SUB  /**< Operator '-'. */
};

/**
 * @brief Expression node.
 *
 * For OP_VAL only @c op and @c val are initialised.
 * For OP_ADD / OP_SUB @c op, @c val and @c next are initialised.
 */
struct expr {
    enum op op;          /**< Node kind. */
    unsigned int val;    /**< Operand value. */
    struct expr *next;   /**< Next node in the chain. */
};

/**
 * @brief Evaluate an expression.
 *
 * Parses @p s and stores the result in @p *res. On failure returns -1
 * and writes a human-readable message into @p buf_err (at least 64
 * bytes must be available).
 *
 * @param s        Expression string.
 * @param res      Output: evaluation result.
 * @param buf_err  Output: error message buffer.
 * @return 0 on success, -1 on error.
 */
int execute(char *s, unsigned int *res, char *buf_err);
