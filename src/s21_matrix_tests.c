#include "s21_matrix_tests.h"

int main(void) {
  int failed = 0;
  Suite *s;
  SRunner *sr;

  s = suite_create("s21_functions_runner");
  sr = srunner_create(s);

  srunner_add_suite(sr, s21_create_matrix_tests());
  srunner_add_suite(sr, s21_remove_matrix_tests());
  srunner_add_suite(sr, s21_eq_matrix_tests());
  srunner_add_suite(sr, s21_sum_matrix_tests());
  srunner_add_suite(sr, s21_sub_matrix_tests());
  srunner_add_suite(sr, s21_mult_number_tests());
  srunner_add_suite(sr, s21_mult_matrix_tests());
  srunner_add_suite(sr, s21_transpose_tests());
  srunner_add_suite(sr, s21_calc_complements_tests());
  srunner_add_suite(sr, s21_determinant_tests());
  srunner_add_suite(sr, s21_inverse_matrix_tests());
  srunner_add_suite(sr, s21_additional_functions_tests());

  srunner_run_all(sr, CK_NORMAL);
  failed = srunner_ntests_failed(sr);
  srunner_free(sr);
  return failed == 0 ? 0 : 1;
}

START_TEST(check_matrix_error_test) {
  matrix_t matrix;
  matrix.rows = -1;
  matrix.columns = 100;
  ck_assert_int_eq(s21_check_matrix(&matrix), INCORRECT_MATRIX);
}
END_TEST

START_TEST(check_matrix_successful_test) {
  matrix_t matrix;
  int status = s21_create_matrix(3, 3, &matrix);
  ck_assert_int_eq(status, OK);
  ck_assert_int_eq(s21_check_matrix(&matrix), OK);
  s21_remove_matrix(&matrix);
}
END_TEST

START_TEST(fractional_product) {
  matrix_t a, b, c;
  s21_create_matrix(1, 2, &a);
  s21_create_matrix(2, 1, &b);
  a.matrix[0][0] = 0.25;
  a.matrix[0][1] = 0.5;
  b.matrix[0][0] = 2;
  b.matrix[1][0] = 0.5;
  ck_assert_int_eq(s21_mult_matrix(&a, &b, &c), OK);
  ck_assert_double_eq_tol(c.matrix[0][0], 0.75, 1e-12);
  s21_remove_matrix(&a);
  s21_remove_matrix(&b);
  s21_remove_matrix(&c);
}
END_TEST

START_TEST(pivot_and_inverse) {
  matrix_t a, inverse, product;
  s21_create_matrix(12, 12, &a);
  for (int i = 0; i < 12; i++) a.matrix[i][(i + 1) % 12] = 2;
  double det;
  ck_assert_int_eq(s21_determinant(&a, &det), OK);
  ck_assert_double_eq(det, -4096);
  ck_assert_int_eq(s21_inverse_matrix(&a, &inverse), OK);
  ck_assert_int_eq(s21_mult_matrix(&a, &inverse, &product), OK);
  for (int i = 0; i < 12; i++)
    for (int j = 0; j < 12; j++)
      ck_assert_double_eq_tol(product.matrix[i][j], i == j ? 1. : 0., 1e-12);
  s21_remove_matrix(&a);
  s21_remove_matrix(&inverse);
  s21_remove_matrix(&product);
}
END_TEST

START_TEST(invalid_storage) {
  matrix_t a = {NULL, 2, 2};
  ck_assert_int_eq(s21_eq_matrix(&a, &a), FAILURE);
  s21_remove_matrix(&a);
  s21_create_matrix(2, 2, &a);
  ck_assert_int_eq(s21_transpose(&a, NULL), INCORRECT_MATRIX);
  ck_assert_int_eq(s21_minor(&a, -1, 0, &a), INCORRECT_MATRIX);
  ck_assert_int_eq(s21_determinant(&a, NULL), INCORRECT_MATRIX);
  s21_remove_matrix(&a);
}
END_TEST

Suite *s21_additional_functions_tests(void) {
  Suite *s = suite_create("s21_additional_functions_tests");
  TCase *tc = tcase_create("Core");
  tcase_add_test(tc, fractional_product);
  tcase_add_test(tc, pivot_and_inverse);
  tcase_add_test(tc, invalid_storage);
  tcase_add_test(tc, check_matrix_error_test);
  tcase_add_test(tc, check_matrix_successful_test);
  suite_add_tcase(s, tc);
  return s;
}

START_TEST(invalid_create_matrix_test) {
  ck_assert_int_eq(s21_create_matrix(0, 0, NULL), INCORRECT_MATRIX);
}
END_TEST

START_TEST(valid_create_matrix_test) {
  matrix_t matrix;
  ck_assert_int_eq(s21_create_matrix(3, 3, &matrix), OK);
  s21_remove_matrix(&matrix);
}
END_TEST

Suite *s21_create_matrix_tests(void) {
  Suite *s = suite_create("s21_create_matrix_tests");
  TCase *tc = tcase_create("Core");
  tcase_add_test(tc, invalid_create_matrix_test);
  tcase_add_test(tc, valid_create_matrix_test);
  suite_add_tcase(s, tc);
  return s;
}

START_TEST(valid_removal_test) {
  matrix_t matrix;
  s21_create_matrix(3, 3, &matrix);
  s21_remove_matrix(&matrix);
  ck_assert_ptr_null(matrix.matrix);
  ck_assert_int_eq(matrix.rows, 0);
  ck_assert_int_eq(matrix.columns, 0);
}
END_TEST

Suite *s21_remove_matrix_tests(void) {
  Suite *s = suite_create("s21_remove_matrix_tests");
  TCase *tc = tcase_create("Core");
  tcase_add_test(tc, valid_removal_test);
  suite_add_tcase(s, tc);
  return s;
}

START_TEST(eq_invalid_matrices_test) {
  matrix_t m1, m2;
  m1.rows = -1;
  m1.columns = 0;
  ck_assert_int_eq(s21_eq_matrix(&m1, &m2), FAILURE);
}
END_TEST

START_TEST(eq_equal_matrices_test) {
  matrix_t m1, m2;
  s21_create_matrix(3, 3, &m1);
  s21_create_matrix(3, 3, &m2);
  for (int i = 0; i < 3; i++)
    for (int j = 0; j < 3; j++) m1.matrix[i][j] = m2.matrix[i][j] = j + 1;
  ck_assert_int_eq(s21_eq_matrix(&m1, &m2), SUCCESS);
  s21_remove_matrix(&m1);
  s21_remove_matrix(&m2);
}
END_TEST

START_TEST(eq_not_equal_matrices_test) {
  matrix_t m1, m2;
  s21_create_matrix(3, 3, &m1);
  s21_create_matrix(3, 3, &m2);
  for (int i = 0; i < 3; i++)
    for (int j = 0; j < 3; j++) {
      m1.matrix[i][j] = j + 1;
      m2.matrix[i][j] = j + 2;
    }
  ck_assert_int_eq(s21_eq_matrix(&m1, &m2), FAILURE);
  s21_remove_matrix(&m1);
  s21_remove_matrix(&m2);
}
END_TEST

Suite *s21_eq_matrix_tests(void) {
  Suite *s = suite_create("s21_eq_matrix_tests");
  TCase *tc = tcase_create("Core");
  tcase_add_test(tc, eq_invalid_matrices_test);
  tcase_add_test(tc, eq_equal_matrices_test);
  tcase_add_test(tc, eq_not_equal_matrices_test);
  suite_add_tcase(s, tc);
  return s;
}

START_TEST(sum_invalid_test) {
  matrix_t m1, m2, result;
  m1.rows = -1;
  m1.columns = 0;
  ck_assert_int_eq(s21_sum_matrix(&m1, &m2, &result), INCORRECT_MATRIX);
}
END_TEST

START_TEST(sum_different_sizes_test) {
  matrix_t m1, m2, result;
  s21_create_matrix(3, 3, &m1);
  s21_create_matrix(3, 4, &m2);
  ck_assert_int_eq(s21_sum_matrix(&m1, &m2, &result), CALCULATION_ERROR);
  s21_remove_matrix(&m1);
  s21_remove_matrix(&m2);
}
END_TEST

START_TEST(sum_right_values_test) {
  matrix_t m1, m2, result;
  s21_create_matrix(3, 3, &m1);
  s21_create_matrix(3, 3, &m2);
  for (int i = 0; i < 3; i++)
    for (int j = 0; j < 3; j++) m1.matrix[i][j] = m2.matrix[i][j] = j + 1;
  ck_assert_int_eq(s21_sum_matrix(&m1, &m2, &result), OK);
  s21_remove_matrix(&m1);
  s21_remove_matrix(&m2);
  s21_remove_matrix(&result);
}
END_TEST

Suite *s21_sum_matrix_tests(void) {
  Suite *s = suite_create("s21_sum_matrix_tests");
  TCase *tc = tcase_create("Core");
  tcase_add_test(tc, sum_invalid_test);
  tcase_add_test(tc, sum_different_sizes_test);
  tcase_add_test(tc, sum_right_values_test);
  suite_add_tcase(s, tc);
  return s;
}

START_TEST(sub_invalid_test) {
  matrix_t m1, m2, result;
  m1.rows = -1;
  m1.columns = 0;
  ck_assert_int_eq(s21_sub_matrix(&m1, &m2, &result), INCORRECT_MATRIX);
}
END_TEST

START_TEST(sub_different_sizes_test) {
  matrix_t m1, m2, result;
  s21_create_matrix(3, 3, &m1);
  s21_create_matrix(3, 4, &m2);
  ck_assert_int_eq(s21_sub_matrix(&m1, &m2, &result), CALCULATION_ERROR);
  s21_remove_matrix(&m1);
  s21_remove_matrix(&m2);
}
END_TEST

START_TEST(sub_right_values_test) {
  matrix_t m1, m2, result;
  s21_create_matrix(3, 3, &m1);
  s21_create_matrix(3, 3, &m2);
  for (int i = 0; i < 3; i++)
    for (int j = 0; j < 3; j++) m1.matrix[i][j] = m2.matrix[i][j] = j + 1;
  ck_assert_int_eq(s21_sub_matrix(&m1, &m2, &result), OK);
  s21_remove_matrix(&m1);
  s21_remove_matrix(&m2);
  s21_remove_matrix(&result);
}
END_TEST

Suite *s21_sub_matrix_tests(void) {
  Suite *s = suite_create("s21_sub_matrix_tests");
  TCase *tc = tcase_create("Core");
  tcase_add_test(tc, sub_invalid_test);
  tcase_add_test(tc, sub_different_sizes_test);
  tcase_add_test(tc, sub_right_values_test);
  suite_add_tcase(s, tc);
  return s;
}

START_TEST(mult_number_invalid_test) {
  matrix_t m1, result;
  m1.rows = -1;
  m1.columns = 0;
  ck_assert_int_eq(s21_mult_number(&m1, 123, &result), INCORRECT_MATRIX);
}
END_TEST

START_TEST(mult_number_right_test) {
  matrix_t m, result;
  s21_create_matrix(3, 3, &m);
  ck_assert_int_eq(s21_mult_number(&m, 2, &result), OK);
  s21_remove_matrix(&m);
  s21_remove_matrix(&result);
}
END_TEST

Suite *s21_mult_number_tests(void) {
  Suite *s = suite_create("s21_mult_number_tests");
  TCase *tc = tcase_create("Core");
  tcase_add_test(tc, mult_number_invalid_test);
  tcase_add_test(tc, mult_number_right_test);
  suite_add_tcase(s, tc);
  return s;
}

START_TEST(mult_matrix_invalid_test) {
  matrix_t m1, m2, result;
  m1.rows = -1;
  m1.columns = 0;
  ck_assert_int_eq(s21_mult_matrix(&m1, &m2, &result), INCORRECT_MATRIX);
}
END_TEST

START_TEST(mult_matrix_calc_error_test) {
  matrix_t m1, m2, result;
  s21_create_matrix(1, 2, &m1);
  s21_create_matrix(3, 4, &m2);
  ck_assert_int_eq(s21_mult_matrix(&m1, &m2, &result), CALCULATION_ERROR);
  s21_remove_matrix(&m1);
  s21_remove_matrix(&m2);
}
END_TEST

START_TEST(mult_matrix_right_test) {
  matrix_t m1, m2, result;
  s21_create_matrix(3, 4, &m1);
  s21_create_matrix(4, 3, &m2);
  ck_assert_int_eq(s21_mult_matrix(&m1, &m2, &result), OK);
  s21_remove_matrix(&m1);
  s21_remove_matrix(&m2);
  s21_remove_matrix(&result);
}
END_TEST

Suite *s21_mult_matrix_tests(void) {
  Suite *s = suite_create("s21_mult_matrix_tests");
  TCase *tc = tcase_create("Core");
  tcase_add_test(tc, mult_matrix_invalid_test);
  tcase_add_test(tc, mult_matrix_calc_error_test);
  tcase_add_test(tc, mult_matrix_right_test);
  suite_add_tcase(s, tc);
  return s;
}

START_TEST(transpose_invalid_test) {
  matrix_t m, result;
  m.rows = -1;
  m.columns = 0;
  ck_assert_int_eq(s21_transpose(&m, &result), INCORRECT_MATRIX);
}
END_TEST

START_TEST(transpose_right_test) {
  matrix_t m, result;
  s21_create_matrix(3, 3, &m);
  ck_assert_int_eq(s21_transpose(&m, &result), OK);
  s21_remove_matrix(&m);
  s21_remove_matrix(&result);
}
END_TEST

Suite *s21_transpose_tests(void) {
  Suite *s = suite_create("s21_transpose_tests");
  TCase *tc = tcase_create("Core");
  tcase_add_test(tc, transpose_invalid_test);
  tcase_add_test(tc, transpose_right_test);
  suite_add_tcase(s, tc);
  return s;
}

START_TEST(calc_complements_invalid_test) {
  matrix_t m, result;
  m.rows = -1;
  m.columns = 100;
  ck_assert_int_eq(s21_calc_complements(&m, &result), INCORRECT_MATRIX);
}
END_TEST

START_TEST(calc_complements_calc_error_test) {
  matrix_t m, result;
  s21_create_matrix(3, 4, &m);
  ck_assert_int_eq(s21_calc_complements(&m, &result), CALCULATION_ERROR);
  s21_remove_matrix(&m);
}
END_TEST

START_TEST(calc_complements_right_test) {
  matrix_t m, result;
  s21_create_matrix(3, 3, &m);
  for (int i = 0; i < 3; i++)
    for (int j = 0; j < 3; j++) m.matrix[i][j] = j + 3;
  ck_assert_int_eq(s21_calc_complements(&m, &result), OK);
  s21_remove_matrix(&m);
  s21_remove_matrix(&result);
}
END_TEST

Suite *s21_calc_complements_tests(void) {
  Suite *s = suite_create("s21_calc_complements_tests");
  TCase *tc = tcase_create("Core");
  tcase_add_test(tc, calc_complements_invalid_test);
  tcase_add_test(tc, calc_complements_calc_error_test);
  tcase_add_test(tc, calc_complements_right_test);
  suite_add_tcase(s, tc);
  return s;
}

START_TEST(determinant_invalid_test) {
  matrix_t m;
  double res;
  m.rows = -1;
  m.columns = 100;
  ck_assert_int_eq(s21_determinant(&m, &res), INCORRECT_MATRIX);
}
END_TEST

START_TEST(determinant_2x2_test) {
  matrix_t m;
  double res;
  s21_create_matrix(2, 2, &m);
  m.matrix[0][0] = 1;
  m.matrix[0][1] = 2;
  m.matrix[1][0] = 3;
  m.matrix[1][1] = 4;
  ck_assert_int_eq(s21_determinant(&m, &res), OK);
  s21_remove_matrix(&m);
}
END_TEST

START_TEST(determinant_1x1_test) {
  matrix_t m;
  double res;
  s21_create_matrix(1, 1, &m);
  m.matrix[0][0] = 5;
  ck_assert_int_eq(s21_determinant(&m, &res), OK);
  s21_remove_matrix(&m);
}
END_TEST

START_TEST(determinant_4x4_test) {
  matrix_t m;
  double res;
  s21_create_matrix(4, 4, &m);
  for (int i = 0; i < 4; i++)
    for (int j = 0; j < 4; j++) m.matrix[i][j] = j + 3;
  ck_assert_int_eq(s21_determinant(&m, &res), OK);
  s21_remove_matrix(&m);
}
END_TEST

Suite *s21_determinant_tests(void) {
  Suite *s = suite_create("s21_determinant_tests");
  TCase *tc = tcase_create("Core");
  tcase_add_test(tc, determinant_invalid_test);
  tcase_add_test(tc, determinant_2x2_test);
  tcase_add_test(tc, determinant_1x1_test);
  tcase_add_test(tc, determinant_4x4_test);
  suite_add_tcase(s, tc);
  return s;
}

START_TEST(inverse_invalid_test) {
  matrix_t m, result;
  m.rows = -1;
  m.columns = 100;
  ck_assert_int_eq(s21_inverse_matrix(&m, &result), INCORRECT_MATRIX);
}
END_TEST

START_TEST(inverse_calc_error_test) {
  matrix_t m, result;
  s21_create_matrix(3, 4, &m);
  ck_assert_int_eq(s21_inverse_matrix(&m, &result), CALCULATION_ERROR);
  s21_remove_matrix(&m);
}
END_TEST

START_TEST(inverse_1x1_calc_error_test) {
  matrix_t m, result;
  s21_create_matrix(1, 1, &m);
  m.matrix[0][0] = 0;
  ck_assert_int_eq(s21_inverse_matrix(&m, &result), CALCULATION_ERROR);
  s21_remove_matrix(&m);
}
END_TEST

START_TEST(inverse_determinant_zero_calc_error_test) {
  matrix_t m, result;
  s21_create_matrix(3, 3, &m);
  for (int i = 0; i < 3; i++)
    for (int j = 0; j < 3; j++) m.matrix[i][j] = j + 1;
  ck_assert_int_eq(s21_inverse_matrix(&m, &result), CALCULATION_ERROR);
  s21_remove_matrix(&m);
}
END_TEST

START_TEST(inverse_right_values_test) {
  matrix_t m, result;
  s21_create_matrix(3, 3, &m);
  m.matrix[0][0] = 2;
  m.matrix[0][1] = 5;
  m.matrix[0][2] = 7;
  m.matrix[1][0] = 6;
  m.matrix[1][1] = 3;
  m.matrix[1][2] = 4;
  m.matrix[2][0] = 5;
  m.matrix[2][1] = -2;
  m.matrix[2][2] = -3;
  ck_assert_int_eq(s21_inverse_matrix(&m, &result), OK);
  s21_remove_matrix(&m);
  s21_remove_matrix(&result);
}
END_TEST

Suite *s21_inverse_matrix_tests(void) {
  Suite *s = suite_create("s21_inverse_matrix_tests");
  TCase *tc = tcase_create("Core");
  tcase_add_test(tc, inverse_invalid_test);
  tcase_add_test(tc, inverse_calc_error_test);
  tcase_add_test(tc, inverse_1x1_calc_error_test);
  tcase_add_test(tc, inverse_determinant_zero_calc_error_test);
  tcase_add_test(tc, inverse_right_values_test);
  suite_add_tcase(s, tc);
  return s;
}
