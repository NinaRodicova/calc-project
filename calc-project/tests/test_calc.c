#include <check.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include <libintl.h>
#include "calc.h"

#define _(STRING) gettext(STRING)

START_TEST(test_single_number) {
    unsigned int res = 0;
    char buf_err[64] = {0};
    ck_assert_int_eq(execute("123", &res, buf_err), 0);
    ck_assert_uint_eq(res, 123);
}
END_TEST

START_TEST(test_add) {
    unsigned int res = 0;
    char buf_err[64] = {0};
    ck_assert_int_eq(execute("2+3", &res, buf_err), 0);
    ck_assert_uint_eq(res, 5);
}
END_TEST

START_TEST(test_sub) {
    unsigned int res = 0;
    char buf_err[64] = {0};
    ck_assert_int_eq(execute("10-4", &res, buf_err), 0);
    ck_assert_uint_eq(res, 6);
}
END_TEST

START_TEST(test_chain) {
    unsigned int res = 0;
    char buf_err[64] = {0};
    ck_assert_int_eq(execute("1+2-3+4", &res, buf_err), 0);
    ck_assert_uint_eq(res, 4);
}
END_TEST

START_TEST(test_spaces) {
    unsigned int res = 0;
    char buf_err[64] = {0};
    ck_assert_int_eq(execute("  2  +  3-  1  ", &res, buf_err), 0);
    ck_assert_uint_eq(res, 4);
}
END_TEST

START_TEST(test_empty_msg) {
    unsigned int res = 0;
    char buf_err[64] = {0};
    ck_assert_int_eq(execute("", &res, buf_err), -1);
    ck_assert_str_eq(buf_err, _("unexpected end"));
}
END_TEST

START_TEST(test_only_spaces_msg) {
    unsigned int res = 0;
    char buf_err[64] = {0};
    ck_assert_int_eq(execute("   ", &res, buf_err), -1);
    ck_assert_str_eq(buf_err, _("unexpected end"));
}
END_TEST

START_TEST(test_trailing_operator_msg) {
    unsigned int res = 0;
    char buf_err[64] = {0};
    ck_assert_int_eq(execute("2+", &res, buf_err), -1);
    ck_assert_str_eq(buf_err, _("unexpected end"));
}
END_TEST

START_TEST(test_bad_operator_msg) {
    unsigned int res = 0;
    char buf_err[64] = {0};
    ck_assert_int_eq(execute("2*3", &res, buf_err), -1);
    ck_assert(strstr(buf_err, _("expected '+' or '-'")) != NULL);
    ck_assert(strchr(buf_err, '*') != NULL);
}
END_TEST

START_TEST(test_starts_with_operator_msg) {
    unsigned int res = 0;
    char buf_err[64] = {0};
    /* '+' в начале: parse_n не находит цифру */
    ck_assert_int_eq(execute("+2", &res, buf_err), -1);
    ck_assert(strstr(buf_err, _("expected digit")) != NULL);
    ck_assert(strchr(buf_err, '+') != NULL);
}
END_TEST

START_TEST(test_letters_msg) {
    unsigned int res = 0;
    char buf_err[64] = {0};
    ck_assert_int_eq(execute("abc", &res, buf_err), -1);
    ck_assert(strstr(buf_err, _("expected digit")) != NULL);
    ck_assert(strchr(buf_err, 'a') != NULL);
}
END_TEST

START_TEST(test_two_numbers_no_op_msg) {
    unsigned int res = 0;
    char buf_err[64] = {0};
    ck_assert_int_eq(execute("2 3", &res, buf_err), -1);
    ck_assert(strstr(buf_err, _("expected '+' or '-' but got '3'")) != NULL);
    ck_assert(strchr(buf_err, '3') != NULL);
}
END_TEST

START_TEST(test_null_s_msg) {
    unsigned int res = 0;
    char buf_err[64] = {0};
    ck_assert_int_eq(execute(NULL, &res, buf_err), -1);
    ck_assert(strstr(buf_err, _("null pointer")) != NULL);
}
END_TEST

static Suite *
calc_suite(void) {
    Suite *s = suite_create("calc");
    TCase *tc_ok = tcase_create("ok");
    TCase *tc_err = tcase_create("errors");
    TCase *tc_edge = tcase_create("edge");

    tcase_add_test(tc_ok, test_single_number);
    tcase_add_test(tc_ok, test_add);
    tcase_add_test(tc_ok, test_sub);
    tcase_add_test(tc_ok, test_chain);
    tcase_add_test(tc_ok, test_spaces);

    tcase_add_test(tc_err, test_empty_msg);
    tcase_add_test(tc_err, test_only_spaces_msg);
    tcase_add_test(tc_err, test_trailing_operator_msg);
    tcase_add_test(tc_err, test_bad_operator_msg);
    tcase_add_test(tc_err, test_starts_with_operator_msg);
    tcase_add_test(tc_err, test_letters_msg);
    tcase_add_test(tc_err, test_two_numbers_no_op_msg);

    tcase_add_test(tc_edge, test_null_s_msg);

    suite_add_tcase(s, tc_ok);
    suite_add_tcase(s, tc_err);
    suite_add_tcase(s, tc_edge);
    return s;
}

int
main(void) {
    setlocale(LC_ALL, "");
    bindtextdomain("calc-project", "/usr/local/share/locale");
    textdomain("calc-project");

    Suite *s = calc_suite();
    SRunner *sr = srunner_create(s);
    srunner_run_all(sr, CK_NORMAL);
    int failed = srunner_ntests_failed(sr);
    srunner_free(sr);
    return failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
