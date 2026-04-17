#include <check.h>

#include "s21_matrix.h"

START_TEST(test_s21_create_matrix_1) {
  matrix_t mat;
  int res = s21_create_matrix(3, 3, &mat);
  ck_assert_int_eq(res, OK);
  ck_assert_int_eq(mat.rows, 3);
  ck_assert_int_eq(mat.columns, 3);
  s21_remove_matrix(&mat);
}
END_TEST

START_TEST(test_s21_create_matrix_2) {
  matrix_t mat;
  ck_assert_int_eq(s21_create_matrix(0, 3, &mat), notCorrectMatrix);
  ck_assert_int_eq(s21_create_matrix(3, 3, NULL), notCorrectMatrix);
}
END_TEST

START_TEST(test_s21_remove_matrix_1) {
  matrix_t mat;
  s21_create_matrix(3, 3, &mat);
  s21_remove_matrix(&mat);
  ck_assert_ptr_eq(mat.matrix, NULL);
  ck_assert_int_eq(mat.rows, 0);
  ck_assert_int_eq(mat.columns, 0);
}
END_TEST

START_TEST(test_s21_eq_matrix_1) {
  matrix_t A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  A.matrix[0][0] = 1.0000001;
  A.matrix[0][1] = 2.0;
  B.matrix[0][0] = 1.0000002;
  B.matrix[0][1] = 2.0;

  ck_assert_int_eq(s21_eq_matrix(&A, &B), FAILURE);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_s21_sum_matrix_1) {
  matrix_t A, B, result;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[1][0] = 3.0;
  A.matrix[1][1] = 4.0;

  B.matrix[0][0] = 5.0;
  B.matrix[0][1] = 6.0;
  B.matrix[1][0] = 7.0;
  B.matrix[1][1] = 8.0;

  int res = s21_sum_matrix(&A, &B, &result);
  ck_assert_int_eq(res, OK);
  ck_assert_double_eq(result.matrix[0][0], 6.0);
  ck_assert_double_eq(result.matrix[1][1], 12.0);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_sum_matrix_2) {
  matrix_t A, B, result;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(3, 3, &B);

  ck_assert_int_eq(s21_sum_matrix(&A, &B, &result), calculationError);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_s21_sub_matrix_1) {
  matrix_t A, B, result;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  A.matrix[0][0] = 5.0;
  A.matrix[0][1] = 6.0;
  A.matrix[1][0] = 7.0;
  A.matrix[1][1] = 8.0;

  B.matrix[0][0] = 1.0;
  B.matrix[0][1] = 2.0;
  B.matrix[1][0] = 3.0;
  B.matrix[1][1] = 4.0;

  int res = s21_sub_matrix(&A, &B, &result);
  ck_assert_int_eq(res, OK);
  ck_assert_double_eq(result.matrix[0][0], 4.0);
  ck_assert_double_eq(result.matrix[1][1], 4.0);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_mult_number_1) {
  matrix_t A, result;
  double number = 2.5;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[1][0] = 3.0;
  A.matrix[1][1] = 4.0;

  int res = s21_mult_number(&A, number, &result);
  ck_assert_int_eq(res, OK);
  ck_assert_double_eq_tol(result.matrix[0][0], 2.5, 1e-6);
  ck_assert_double_eq_tol(result.matrix[1][1], 10.0, 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_mult_number_2) {
  matrix_t A, result;
  double number = 2.5;
  s21_create_matrix(2, 2, &A);

  ck_assert_int_eq(s21_mult_number(NULL, number, &result), notCorrectMatrix);

  A.columns = -1;
  ck_assert_int_eq(s21_mult_number(&A, number, &result), notCorrectMatrix);
  A.columns = 2;

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_s21_mult_number_3) {
  matrix_t A, result;
  double number = 0.0;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[1][0] = 3.0;
  A.matrix[1][1] = 4.0;

  int res = s21_mult_number(&A, number, &result);
  ck_assert_int_eq(res, OK);
  ck_assert_double_eq_tol(result.matrix[0][0], 0.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[1][1], 0.0, 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_mult_matrix_1) {
  matrix_t A, B, result;
  s21_create_matrix(2, 3, &A);
  s21_create_matrix(3, 2, &B);

  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[0][2] = 3.0;
  A.matrix[1][0] = 4.0;
  A.matrix[1][1] = 5.0;
  A.matrix[1][2] = 6.0;

  B.matrix[0][0] = 7.0;
  B.matrix[0][1] = 8.0;
  B.matrix[1][0] = 9.0;
  B.matrix[1][1] = 10.0;
  B.matrix[2][0] = 11.0;
  B.matrix[2][1] = 12.0;

  int res = s21_mult_matrix(&A, &B, &result);
  ck_assert_int_eq(res, OK);
  ck_assert_double_eq_tol(result.matrix[0][0], 58.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[1][1], 154.0, 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_mult_matrix_2) {
  matrix_t A, B, result;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(3, 3, &B);

  ck_assert_int_eq(s21_mult_matrix(&A, &B, &result), calculationError);
  ck_assert_int_eq(s21_mult_matrix(NULL, &B, &result), notCorrectMatrix);
  ck_assert_int_eq(s21_mult_matrix(&A, NULL, &result), notCorrectMatrix);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_s21_mult_matrix_3) {
  matrix_t A, B, result;
  s21_create_matrix(1, 1, &A);
  s21_create_matrix(1, 1, &B);

  A.matrix[0][0] = 2.0;
  B.matrix[0][0] = 3.0;

  int res = s21_mult_matrix(&A, &B, &result);
  ck_assert_int_eq(res, OK);
  ck_assert_double_eq_tol(result.matrix[0][0], 6.0, 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_transpose_1) {
  matrix_t A, result;
  s21_create_matrix(2, 3, &A);

  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[0][2] = 3.0;
  A.matrix[1][0] = 4.0;
  A.matrix[1][1] = 5.0;
  A.matrix[1][2] = 6.0;

  int res = s21_transpose(&A, &result);
  ck_assert_int_eq(res, OK);

  ck_assert_int_eq(result.rows, 3);
  ck_assert_int_eq(result.columns, 2);
  ck_assert_double_eq_tol(result.matrix[0][0], 1.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[0][1], 4.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[2][1], 6.0, 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_transpose_2) {
  matrix_t A, result;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[1][0] = 3.0;
  A.matrix[1][1] = 4.0;

  int res = s21_transpose(&A, &result);
  ck_assert_int_eq(res, OK);

  ck_assert_double_eq_tol(result.matrix[0][0], 1.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[0][1], 3.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[1][0], 2.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[1][1], 4.0, 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_transpose_3) {
  matrix_t A, result;
  s21_create_matrix(1, 3, &A);

  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[0][2] = 3.0;

  int res = s21_transpose(&A, &result);
  ck_assert_int_eq(res, OK);

  ck_assert_int_eq(result.rows, 3);
  ck_assert_int_eq(result.columns, 1);
  ck_assert_double_eq_tol(result.matrix[0][0], 1.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[1][0], 2.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[2][0], 3.0, 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_transpose_4) {
  matrix_t A, result;
  s21_create_matrix(2, 2, &A);

  ck_assert_int_eq(s21_transpose(NULL, &result), notCorrectMatrix);
  ck_assert_int_eq(s21_transpose(&A, NULL), notCorrectMatrix);

  A.rows = -1;
  ck_assert_int_eq(s21_transpose(&A, &result), notCorrectMatrix);
  A.rows = 2;

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_s21_transpose_5) {
  matrix_t A, result;
  s21_create_matrix(1, 1, &A);

  A.matrix[0][0] = 5.0;

  int res = s21_transpose(&A, &result);
  ck_assert_int_eq(res, OK);

  ck_assert_int_eq(result.rows, 1);
  ck_assert_int_eq(result.columns, 1);
  ck_assert_double_eq_tol(result.matrix[0][0], 5.0, 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_transpose_6) {
  matrix_t A, result;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = INFINITY;
  A.matrix[1][0] = 3.0;
  A.matrix[1][1] = 4.0;

  int res = s21_transpose(&A, &result);
  ck_assert_int_eq(res, calculationError);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_calc_complements_1) {
  matrix_t A, result;
  s21_create_matrix(3, 3, &A);

  double const values[] = {1, 2, 3, 0, 4, 5, 1, 0, 6};
  for (int i = 0, k = 0; i < 3; i++)
    for (int j = 0; j < 3; j++) A.matrix[i][j] = values[k++];

  int res = s21_calc_complements(&A, &result);
  ck_assert_int_eq(res, OK);
  ck_assert_double_eq_tol(result.matrix[0][0], 24.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[0][1], 5.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[1][0], -12.0, 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_calc_complements_2) {
  matrix_t A, result;
  s21_create_matrix(2, 3, &A);
  ck_assert_int_eq(s21_calc_complements(&A, &result), calculationError);
  s21_remove_matrix(&A);
  ck_assert_int_eq(s21_calc_complements(NULL, &result), notCorrectMatrix);
}
END_TEST

START_TEST(test_s21_calc_complements_3) {
  matrix_t A, result;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[1][0] = 3.0;
  A.matrix[1][1] = 4.0;

  int res = s21_calc_complements(&A, &result);
  ck_assert_int_eq(res, OK);
  ck_assert_double_eq_tol(result.matrix[0][0], 4.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[0][1], -3.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[1][0], -2.0, 1e-6);
  ck_assert_double_eq_tol(result.matrix[1][1], 1.0, 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_determinant_1) {
  matrix_t A;
  double det = 0.0;
  s21_create_matrix(3, 3, &A);

  double const values[] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
  for (int i = 0, k = 0; i < 3; i++)
    for (int j = 0; j < 3; j++) A.matrix[i][j] = values[k++];

  int res = s21_determinant(&A, &det);
  ck_assert_int_eq(res, OK);
  ck_assert_double_eq_tol(det, 0.0, 1e-6);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_s21_determinant_4) {
  matrix_t A;
  double det = 0.0;
  s21_create_matrix(4, 4, &A);

  const double values[16] = {1, 0, 2, -1, 3, 0, 0, 5, 2, 1, 4, -3, 1, 0, 5, 0};

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      A.matrix[i][j] = values[i * 4 + j];
    }
  }

  int res = s21_determinant(&A, &det);
  ck_assert_int_eq(res, OK);
  ck_assert_double_eq_tol(det, 30.0, 1e-6);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_s21_determinant_5) {
  matrix_t A;
  double det = 0.0;
  s21_create_matrix(5, 5, &A);

  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      A.matrix[i][j] = (i == j) ? (i + 1) : 0;
    }
  }

  int res = s21_determinant(&A, &det);
  ck_assert_int_eq(res, OK);
  ck_assert_double_eq_tol(det, 120.0, 1e-6);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_s21_inverse_matrix_1) {
  matrix_t A, result;
  s21_create_matrix(1, 1, &A);
  A.matrix[0][0] = 5.0;

  int res = s21_inverse_matrix(&A, &result);
  ck_assert_int_eq(res, OK);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_inverse_matrix_2) {
  matrix_t A, result;
  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[1][0] = 3.0;
  A.matrix[1][1] = 4.0;

  int res = s21_inverse_matrix(&A, &result);
  ck_assert_int_eq(res, OK);

  matrix_t expected;
  s21_create_matrix(2, 2, &expected);
  expected.matrix[0][0] = -2.0;
  expected.matrix[0][1] = 1.0;
  expected.matrix[1][0] = 1.5;
  expected.matrix[1][1] = -0.5;

  ck_assert_int_eq(s21_eq_matrix(&result, &expected), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
  s21_remove_matrix(&expected);
}
END_TEST

START_TEST(test_s21_inverse_matrix_3) {
  matrix_t A, result;
  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = 2.0;
  A.matrix[0][1] = 5.0;
  A.matrix[0][2] = 7.0;
  A.matrix[1][0] = 6.0;
  A.matrix[1][1] = 3.0;
  A.matrix[1][2] = 4.0;
  A.matrix[2][0] = 5.0;
  A.matrix[2][1] = -2.0;
  A.matrix[2][2] = -3.0;

  int res = s21_inverse_matrix(&A, &result);
  ck_assert_int_eq(res, OK);

  matrix_t expected;
  s21_create_matrix(3, 3, &expected);
  expected.matrix[0][0] = 1.0;
  expected.matrix[0][1] = -1.0;
  expected.matrix[0][2] = 1.0;
  expected.matrix[1][0] = -38.0;
  expected.matrix[1][1] = 41.0;
  expected.matrix[1][2] = -34.0;
  expected.matrix[2][0] = 27.0;
  expected.matrix[2][1] = -29.0;
  expected.matrix[2][2] = 24.0;

  ck_assert_int_eq(s21_eq_matrix(&result, &expected), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
  s21_remove_matrix(&expected);
}
END_TEST

START_TEST(test_s21_inverse_matrix_4) {
  matrix_t A, result;
  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[1][0] = 2.0;
  A.matrix[1][1] = 4.0;

  int res = s21_inverse_matrix(&A, &result);
  ck_assert_int_eq(res, calculationError);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_s21_inverse_matrix_5) {
  matrix_t *A = NULL;
  matrix_t result;

  int res = s21_inverse_matrix(A, &result);
  ck_assert_int_eq(res, notCorrectMatrix);
}
END_TEST

START_TEST(test_s21_inverse_matrix_6) {
  matrix_t A, result;
  s21_create_matrix(2, 3, &A);

  int res = s21_inverse_matrix(&A, &result);
  ck_assert_int_eq(res, calculationError);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_s21_inverse_matrix_7) {
  matrix_t A, result;
  s21_create_matrix(3, 3, &A);

  for (int i = 0; i < A.rows; i++) {
    for (int j = 0; j < A.columns; j++) {
      A.matrix[i][j] = 0.0;
    }
  }

  int res = s21_inverse_matrix(&A, &result);
  ck_assert_int_eq(res, calculationError);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_s21_inverse_matrix_8) {
  matrix_t A = {0}, result;

  int res = s21_inverse_matrix(&A, &result);
  ck_assert_int_eq(res, notCorrectMatrix);
}
END_TEST

START_TEST(test_s21_inverse_matrix_9) {
  matrix_t A, *result = NULL;
  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[1][0] = 3.0;
  A.matrix[1][1] = 4.0;

  int res = s21_inverse_matrix(&A, result);
  ck_assert_int_eq(res, notCorrectMatrix);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_s21_inverse_matrix_10) {
  matrix_t A, result;
  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 1e-15;
  A.matrix[0][1] = 2e-15;
  A.matrix[1][0] = 3e-15;
  A.matrix[1][1] = 4e-15;

  int res = s21_inverse_matrix(&A, &result);
  ck_assert_int_eq(res, calculationError);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_s21_create_matrix_3) {
  matrix_t result;
  int res = s21_create_matrix(-1, 3, &result);
  ck_assert_int_eq(res, notCorrectMatrix);
}
END_TEST

START_TEST(test_s21_create_matrix_4) {
  matrix_t result;
  int res = s21_create_matrix(3, 0, &result);
  ck_assert_int_eq(res, notCorrectMatrix);
}
END_TEST

START_TEST(test_s21_create_matrix_5) {
  int res = s21_create_matrix(3, 3, NULL);
  ck_assert_int_eq(res, notCorrectMatrix);
}
END_TEST

START_TEST(test_s21_eq_matrix_2) {
  int res = s21_eq_matrix(NULL, NULL);
  ck_assert_int_eq(res, FAILURE);
}
END_TEST

START_TEST(test_s21_eq_matrix_3) {
  matrix_t B;
  s21_create_matrix(2, 2, &B);

  int res = s21_eq_matrix(NULL, &B);
  ck_assert_int_eq(res, FAILURE);

  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_s21_eq_matrix_4) {
  matrix_t A;
  s21_create_matrix(2, 2, &A);

  int res = s21_eq_matrix(&A, NULL);
  ck_assert_int_eq(res, FAILURE);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_s21_eq_matrix_5) {
  matrix_t A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(3, 3, &B);

  int res = s21_eq_matrix(&A, &B);
  ck_assert_int_eq(res, FAILURE);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_s21_eq_matrix_6) {
  matrix_t A = {0}, B = {0};
  int res = s21_eq_matrix(&A, &B);
  ck_assert_int_eq(res, FAILURE);
}
END_TEST

START_TEST(test_s21_eq_matrix_7) {
  matrix_t A, B;
  s21_create_matrix(2, 2, &A);
  B.rows = 2;
  B.columns = 2;
  B.matrix = NULL;

  int res = s21_eq_matrix(&A, &B);
  ck_assert_int_eq(res, FAILURE);

  s21_remove_matrix(&A);
}
END_TEST

Suite *matrix_suite(void) {
  Suite *s = suite_create("Matrix");
  TCase *tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_s21_create_matrix_1);
  tcase_add_test(tc_core, test_s21_create_matrix_2);
  tcase_add_test(tc_core, test_s21_create_matrix_3);
  tcase_add_test(tc_core, test_s21_create_matrix_4);
  tcase_add_test(tc_core, test_s21_create_matrix_5);

  tcase_add_test(tc_core, test_s21_remove_matrix_1);

  tcase_add_test(tc_core, test_s21_eq_matrix_1);
  tcase_add_test(tc_core, test_s21_eq_matrix_2);
  tcase_add_test(tc_core, test_s21_eq_matrix_3);
  tcase_add_test(tc_core, test_s21_eq_matrix_4);
  tcase_add_test(tc_core, test_s21_eq_matrix_5);
  tcase_add_test(tc_core, test_s21_eq_matrix_6);
  tcase_add_test(tc_core, test_s21_eq_matrix_7);

  tcase_add_test(tc_core, test_s21_sum_matrix_1);
  tcase_add_test(tc_core, test_s21_sum_matrix_2);

  tcase_add_test(tc_core, test_s21_sub_matrix_1);

  tcase_add_test(tc_core, test_s21_mult_number_1);
  tcase_add_test(tc_core, test_s21_mult_number_2);
  tcase_add_test(tc_core, test_s21_mult_number_3);

  tcase_add_test(tc_core, test_s21_mult_matrix_1);
  tcase_add_test(tc_core, test_s21_mult_matrix_2);
  tcase_add_test(tc_core, test_s21_mult_matrix_3);

  tcase_add_test(tc_core, test_s21_transpose_1);
  tcase_add_test(tc_core, test_s21_transpose_2);
  tcase_add_test(tc_core, test_s21_transpose_3);
  tcase_add_test(tc_core, test_s21_transpose_4);
  tcase_add_test(tc_core, test_s21_transpose_5);
  tcase_add_test(tc_core, test_s21_transpose_6);

  tcase_add_test(tc_core, test_s21_determinant_1);
  tcase_add_test(tc_core, test_s21_determinant_4);
  tcase_add_test(tc_core, test_s21_determinant_5);

  tcase_add_test(tc_core, test_s21_calc_complements_1);
  tcase_add_test(tc_core, test_s21_calc_complements_2);
  tcase_add_test(tc_core, test_s21_calc_complements_3);

  tcase_add_test(tc_core, test_s21_inverse_matrix_1);
  tcase_add_test(tc_core, test_s21_inverse_matrix_2);
  tcase_add_test(tc_core, test_s21_inverse_matrix_3);
  tcase_add_test(tc_core, test_s21_inverse_matrix_4);
  tcase_add_test(tc_core, test_s21_inverse_matrix_5);
  tcase_add_test(tc_core, test_s21_inverse_matrix_6);
  tcase_add_test(tc_core, test_s21_inverse_matrix_7);
  tcase_add_test(tc_core, test_s21_inverse_matrix_8);
  tcase_add_test(tc_core, test_s21_inverse_matrix_9);
  tcase_add_test(tc_core, test_s21_inverse_matrix_10);

  suite_add_tcase(s, tc_core);
  return s;
}

int main(void) {
  int no_failed = 0;
  Suite *s;
  SRunner *runner;

  s = matrix_suite();
  runner = srunner_create(s);

  srunner_run_all(runner, CK_NORMAL);
  no_failed = srunner_ntests_failed(runner);
  srunner_free(runner);

  return (no_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
