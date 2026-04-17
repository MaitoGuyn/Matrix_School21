#include "s21_matrix.h"

int s21_create_matrix(int rows, int columns, matrix_t *result) {
  int error = OK;
  if (result == NULL || rows <= 0 || columns <= 0) return notCorrectMatrix;

  result->rows = rows;
  result->columns = columns;
  result->matrix = NULL;

  result->matrix = (double **)calloc(rows, sizeof(double *));

  if (result->matrix == NULL) error = notCorrectMatrix;

  for (int i = 0; i < rows && error == OK; i++) {
    result->matrix[i] = (double *)calloc(columns, sizeof(double));
    if (result->matrix[i] == NULL) {
      for (int j = 0; j < i; j++) {
        free(result->matrix[j]);
      }
      free(result->matrix);
      error = notCorrectMatrix;
    }
  }

  if (error != OK) {
    result->rows = 0;
    result->columns = 0;
    result->matrix = NULL;
  }

  return error;
}

void s21_remove_matrix(matrix_t *A) {
  if (!s21_is_matrix_valid(A)) return;

  for (int i = 0; i < A->rows; i++) {
    if (A->matrix[i] != NULL) {
      free(A->matrix[i]);
    }
  }
  free(A->matrix);

  A->matrix = NULL;
  A->rows = 0;
  A->columns = 0;
}

void s21_fill_matrix(matrix_t *allMatrix, const double *data) {
  int index = 0;

  for (int i = 0; i < allMatrix->rows; i++) {
    for (int j = 0; j < allMatrix->columns; j++) {
      allMatrix->matrix[i][j] = data[index];
      index++;
    }
  }
}

int s21_is_matrix_valid(matrix_t *A) {
  return (A != NULL) && (A->rows > 0) && (A->columns > 0) &&
         (A->matrix != NULL);
}

double s21_my_round(double num, int digit) {
  double quantity = pow(10, digit);
  return round(num * quantity) / quantity;
}

int s21_eq_matrix(matrix_t *A, matrix_t *B) {
  int error = SUCCESS;

  if (!s21_is_matrix_valid(A) || !s21_is_matrix_valid(B)) return FAILURE;

  if (A->rows != B->rows || A->columns != B->columns) return FAILURE;

  for (int i = 0; i < A->rows && error == SUCCESS; i++) {
    for (int j = 0; j < A->columns && error == SUCCESS; j++) {
      if (s21_my_round(A->matrix[i][j], 7) != s21_my_round(B->matrix[i][j], 7))
        error = FAILURE;
    }
  }
  return error;
}

int s21_sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  int error = OK;
  if (result == NULL) return notCorrectMatrix;
  if (!s21_is_matrix_valid(A) || !s21_is_matrix_valid(B))
    return notCorrectMatrix;

  if (A->rows != B->rows || A->columns != B->columns) return calculationError;

  error = s21_create_matrix(A->rows, B->columns, result);

  for (int i = 0; i < A->rows && error == OK; i++) {
    for (int j = 0; j < A->columns && error == OK; j++) {
      result->matrix[i][j] = A->matrix[i][j] + B->matrix[i][j];
      if (isnan(A->matrix[i][j]) || isinf(A->matrix[i][j]) ||
          isnan(B->matrix[i][j]) || isinf(B->matrix[i][j]))
        error = calculationError;
    }
  }
  return error;
}

int s21_sub_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  int error = OK;
  if (result == NULL) return notCorrectMatrix;
  if (!s21_is_matrix_valid(A) || !s21_is_matrix_valid(B))
    return notCorrectMatrix;

  if (A->rows != B->rows || A->columns != B->columns) return calculationError;

  error = s21_create_matrix(A->rows, B->columns, result);

  for (int i = 0; i < A->rows && error == OK; i++) {
    for (int j = 0; j < A->columns && error == OK; j++) {
      result->matrix[i][j] = A->matrix[i][j] - B->matrix[i][j];
      if (isnan(A->matrix[i][j]) || isinf(A->matrix[i][j]) ||
          isnan(B->matrix[i][j]) || isinf(B->matrix[i][j]))
        error = calculationError;
    }
  }

  return error;
}

int s21_mult_number(matrix_t *A, double number, matrix_t *result) {
  int error = OK;
  if (result == NULL) return notCorrectMatrix;
  if (!s21_is_matrix_valid(A)) return notCorrectMatrix;

  error = s21_create_matrix(A->rows, A->columns, result);

  if (error == 0) {
    for (int i = 0; i < A->rows; i++) {
      for (int j = 0; j < A->columns; j++) {
        result->matrix[i][j] = A->matrix[i][j] * number;
      }
    }
  }

  return error;
}

int s21_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  int error = OK;

  if (result == NULL) return notCorrectMatrix;

  if (!s21_is_matrix_valid(A) || !s21_is_matrix_valid(B))
    return notCorrectMatrix;

  if (A->rows != B->columns) return calculationError;

  error = s21_create_matrix(A->rows, B->columns, result);

  for (int i = 0; i < A->rows && error == OK; i++) {
    for (int j = 0; j < B->columns && error == OK; j++) {
      for (int u = 0; u < A->columns; u++) {
        result->matrix[i][j] += A->matrix[i][u] * B->matrix[u][j];
        if (isnan(A->matrix[i][u]) || isinf(A->matrix[i][u]) ||
            isnan(B->matrix[u][j]) || isinf(B->matrix[u][j]))
          error = calculationError;
      }
    }
  }

  return error;
}

int s21_transpose(matrix_t *A, matrix_t *result) {
  int error = OK;

  if (result == NULL) return notCorrectMatrix;

  if (!s21_is_matrix_valid(A)) return notCorrectMatrix;

  error = s21_create_matrix(A->columns, A->rows, result);

  for (int i = 0; i < A->rows && error == OK; i++) {
    for (int j = 0; j < A->columns && error == OK; j++) {
      result->matrix[j][i] = A->matrix[i][j];
      if (isnan(A->matrix[i][j]) || isinf(A->matrix[i][j]))
        error = calculationError;
    }
  }

  return error;
}

int s21_calc_complements(matrix_t *A, matrix_t *result) {
  int error = OK;

  if (result == NULL) return notCorrectMatrix;

  if (!s21_is_matrix_valid(A)) return notCorrectMatrix;

  if (A->rows != A->columns) return calculationError;

  if (A->rows == 1) {
    error = s21_create_matrix(1, 1, result);
    if (error != OK) return error;
    result->matrix[0][0] = 1;
    return OK;
  }

  error = s21_create_matrix(A->rows, A->columns, result);
  if (error != OK) return error;
  if (result->matrix == NULL) return notCorrectMatrix;

  for (int i = 0; i < result->rows && error == OK; i++) {
    for (int j = 0; j < result->columns && error == OK; j++) {
      matrix_t minot_matrix;
      double minor = 0;

      error = s21_cut_matrix(A, &minot_matrix, i, j);
      if (error != OK) {
        s21_remove_matrix(&minot_matrix);
        return error;
      }
      int error_det = s21_determinant(&minot_matrix, &minor);
      s21_remove_matrix(&minot_matrix);
      if (error_det != OK) error = error_det;

      result->matrix[i][j] = minor * ((i + j) % 2 == 0 ? 1 : -1);
      if (isnan(result->matrix[i][j]) || isinf(result->matrix[i][j]))
        error = calculationError;
    }
  }

  return error;
}

int s21_determinant(matrix_t *A, double *result) {
  if (result == NULL) return notCorrectMatrix;
  if (A->rows != A->columns) return calculationError;
  if (!s21_is_matrix_valid(A)) return notCorrectMatrix;

  int error = OK;
  double temp_result = 0.0;

  if (A->rows == 1) {
    temp_result = A->matrix[0][0];
  } else if (A->rows == 2) {
    temp_result = (A->matrix[0][0] * A->matrix[1][1]) -
                  (A->matrix[0][1] * A->matrix[1][0]);
  } else {
    for (int i = 0; i < A->rows && error == OK; i++) {
      matrix_t minor_matrix;
      double minor = 0.0;

      error = s21_cut_matrix(A, &minor_matrix, 0, i);
      if (error == OK) {
        error = s21_determinant(&minor_matrix, &minor);
      }

      if (error == OK) {
        temp_result += A->matrix[0][i] * ((i % 2 == 0 ? 1 : -1) * minor);
      }

      s21_remove_matrix(&minor_matrix);
    }
  }

  if (error == OK) {
    if (isinf(temp_result) || isnan(temp_result)) {
      error = calculationError;
    } else {
      *result = temp_result;
    }
  }

  return error;
}

int s21_inverse_matrix(matrix_t *A, matrix_t *result) {
  if (result == NULL) return notCorrectMatrix;
  if (!s21_is_matrix_valid(A)) return notCorrectMatrix;
  if (A->rows != A->columns) return calculationError;

  double det = 0;
  int error = s21_determinant(A, &det);

  if (det == 0 || fabs(det) < EPSILON) return calculationError;

  matrix_t temp_matrix = {0};
  if (error == OK) error = s21_calc_complements(A, &temp_matrix);

  matrix_t transpose_matrix = {0};
  if (error == OK) error = s21_transpose(&temp_matrix, &transpose_matrix);
  s21_remove_matrix(&temp_matrix);

  if (error == OK) error = s21_create_matrix(A->rows, A->columns, result);
  if (error != OK) s21_remove_matrix(&transpose_matrix);

  for (int i = 0; i < transpose_matrix.rows && error == OK; i++) {
    for (int j = 0; j < transpose_matrix.columns && error == OK; j++) {
      result->matrix[i][j] = transpose_matrix.matrix[i][j] / det;
      if (isinf(result->matrix[i][j]) || isnan(result->matrix[i][j]))
        error = calculationError;
    }
  }

  s21_remove_matrix(&transpose_matrix);

  return error;
}

int s21_cut_matrix(matrix_t *A, matrix_t *tempMatrix, int index_i,
                   int index_j) {
  if (A->rows <= 1 || A->columns <= 1) {
    return calculationError;
  }

  int sizeArr = (A->columns - 1) * (A->rows - 1);
  double *tempArray = calloc(sizeArr, sizeof(double));
  if (tempArray == NULL) {
    return notCorrectMatrix;
  }

  int error = s21_create_matrix(A->rows - 1, A->columns - 1, tempMatrix);
  if (error == OK) {
    s21_collect(A, tempArray, index_i, index_j);
    s21_fill_matrix(tempMatrix, tempArray);
  }

  free(tempArray);
  return error;
}
void s21_collect(matrix_t *A, double *array, int index_i, int index_j) {
  int InIndex = 0;

  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->rows; j++) {
      if (i != index_i && j != index_j) {
        array[InIndex] = A->matrix[i][j];
        InIndex++;
      }
    }
  }
}