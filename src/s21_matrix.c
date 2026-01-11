#include "s21_matrix.h"

int s21_check_matrix(matrix_t *A) {
  if (A == NULL) {
    return INCORRECT_MATRIX;
  }
  if (A->rows <= 0 || A->columns <= 0) return INCORRECT_MATRIX;

  return OK;
}

int s21_check_calculation_errors(matrix_t *A, matrix_t *B) {
  if (A == NULL || B == NULL) return INCORRECT_MATRIX;
  if (A->rows != B->rows || A->columns != B->columns) return CALCULATION_ERROR;

  return OK;
}

int s21_check_calculation_errors_one(matrix_t *A) {
  if (A == NULL) return INCORRECT_MATRIX;
  if (A->rows != A->columns) return CALCULATION_ERROR;

  return OK;
}

int s21_is_one(matrix_t *A) {
  if (A == NULL) return 0;
  if (A->rows == 1 && A->columns == 1) return 1;

  return 0;
}

int s21_minor(matrix_t *A, int row_to_ignore, int column_to_ignore,
              matrix_t *result) {
  int creation_status = 0;
  if (s21_is_one(A)) {
    creation_status = s21_create_matrix(A->rows, A->columns, result);

    result->matrix[0][0] = 1;
  } else {
    creation_status = s21_create_matrix(A->rows - 1, A->columns - 1, result);
    int new_matrix_rows = 0;
    int new_matrix_columns = 0;

    for (int i = 0; i < A->rows; i++) {
      if (i != row_to_ignore) {
        new_matrix_columns = 0;
        for (int j = 0; j < A->columns; j++) {
          if (j != column_to_ignore) {
            result->matrix[new_matrix_rows][new_matrix_columns] =
                A->matrix[i][j];
            new_matrix_columns++;
          }
        }
        new_matrix_rows++;
      }
    }
  }

  return creation_status;
}
int s21_calc_complements(matrix_t *A, matrix_t *result) {
  if (s21_check_matrix(A)) return INCORRECT_MATRIX;
  if (s21_check_calculation_errors_one(A)) return CALCULATION_ERROR;

  int creation_status = s21_create_matrix(A->rows, A->columns, result);

  matrix_t minor_matrix;

  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      double determinant = 0;
      if (!s21_minor(A, i, j, &minor_matrix)) {
        s21_determinant(&minor_matrix, &determinant);
        result->matrix[i][j] = determinant * ((i + j) % 2 == 0 ? 1 : -1);
      }

      s21_remove_matrix(&minor_matrix);
    }
  }

  return creation_status;
}

int s21_create_matrix(int rows, int columns, matrix_t *result) {
  if (result == NULL) {
    return INCORRECT_MATRIX;
  }
  if (rows <= 0 || columns <= 0) {
    return INCORRECT_MATRIX;
  }

  result->rows = rows;
  result->columns = columns;
  result->matrix = (double **)calloc(rows, sizeof(double *));

  for (int i = 0; i < rows; i++) {
    result->matrix[i] = (double *)calloc(columns, sizeof(double));

    if (result->matrix[i] == NULL) {
      s21_remove_matrix(result);
      return INCORRECT_MATRIX;
    }
  }

  return OK;
}

int s21_determinant(matrix_t *A, double *result) {
  if (s21_check_matrix(A)) return INCORRECT_MATRIX;
  if (s21_check_calculation_errors_one(A)) return CALCULATION_ERROR;

  if (A->rows == 2 && A->columns == 2) {
    *result = (A->matrix[0][0] * A->matrix[1][1]) -
              (A->matrix[0][1] * A->matrix[1][0]);

    return OK;
  }

  if (A->rows == 1 && A->columns == 1) {
    *result = A->matrix[0][0];

    return OK;
  }

  matrix_t minor;
  double determinant = 0;
  for (int i = 0; i < A->columns; i++) {
    if (!s21_minor(A, 0, i, &minor)) {
      double minor_determinant = 0;
      s21_determinant(&minor, &minor_determinant);
      determinant +=
          (A->matrix[0][i] * minor_determinant) * (i % 2 == 0 ? 1 : -1);
    }
    s21_remove_matrix(&minor);
  }

  *result = determinant;
  return OK;
}

int s21_eq_matrix(matrix_t *A, matrix_t *B) {
  if (A == NULL || B == NULL) return INCORRECT_MATRIX;
  if (A->rows != B->rows || A->columns != B->columns) return FAILURE;

  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      if (fabs(A->matrix[i][j] - B->matrix[i][j]) > EPSILON) {
        return FAILURE;
      }
    }
  }

  return SUCCESS;
}

int s21_inverse_matrix(matrix_t *A, matrix_t *result) {
  if (s21_check_matrix(A)) return INCORRECT_MATRIX;
  if (s21_check_calculation_errors_one(A)) return CALCULATION_ERROR;

  double determinant = 0;
  matrix_t transposed_matrix;
  matrix_t calc_complements_copy;

  int determinant_status = s21_determinant(A, &determinant);
  if (determinant_status) return determinant_status;
  if (determinant == 0) return CALCULATION_ERROR;

  int transpose_status = s21_transpose(A, &transposed_matrix);
  if (transpose_status) return transpose_status;

  int calc_complements_status =
      s21_calc_complements(&transposed_matrix, &calc_complements_copy);
  if (calc_complements_status) return calc_complements_status;

  double reversed_determinant = 0;

  reversed_determinant = 1 / determinant;

  int result_status =
      s21_mult_number(&calc_complements_copy, reversed_determinant, result);
  if (result_status) return result_status;

  s21_remove_matrix(&transposed_matrix);
  s21_remove_matrix(&calc_complements_copy);

  return OK;
}

int s21_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  if (s21_check_matrix(A) || s21_check_matrix(B)) return INCORRECT_MATRIX;

  if (A->columns != B->rows) return CALCULATION_ERROR;

  int creation_status = s21_create_matrix(A->rows, B->columns, result);

  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < result->columns; j++) {
      int temp = 0;
      for (int k = 0; k < B->rows; k++) {
        temp += A->matrix[i][k] * B->matrix[k][j];
      }
      result->matrix[i][j] = temp;
    }
  }

  return creation_status;
}

int s21_mult_number(matrix_t *A, double number, matrix_t *result) {
  if (s21_check_matrix(A)) return INCORRECT_MATRIX;

  int creation_status = s21_create_matrix(A->rows, A->columns, result);

  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      result->matrix[i][j] = number * A->matrix[i][j];
    }
  }

  return creation_status;
}

void s21_remove_matrix(matrix_t *A) {
  if (A != NULL) {
    for (int i = 0; i < A->rows; i++) {
      free(A->matrix[i]);
    }
    free(A->matrix);
  }

  if (A) {
    A->matrix = NULL;
    A->rows = 0;
    A->columns = 0;
  }
}

int s21_sub_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  if (s21_check_matrix(A) || s21_check_matrix(B)) return INCORRECT_MATRIX;
  if (s21_check_calculation_errors(A, B)) return CALCULATION_ERROR;

  int creation_status = s21_create_matrix(A->rows, A->columns, result);

  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      result->matrix[i][j] = A->matrix[i][j] - B->matrix[i][j];
    }
  }

  return creation_status;
}

int s21_sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  if (s21_check_matrix(A) || s21_check_matrix(B)) return INCORRECT_MATRIX;
  if (s21_check_calculation_errors(A, B)) return CALCULATION_ERROR;

  int creation_status = s21_create_matrix(A->rows, A->columns, result);

  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      result->matrix[i][j] = A->matrix[i][j] + B->matrix[i][j];
    }
  }

  return creation_status;
}

int s21_transpose(matrix_t *A, matrix_t *result) {
  if (s21_check_matrix(A)) return INCORRECT_MATRIX;

  int creation_status = s21_create_matrix(A->columns, A->rows, result);

  for (int i = 0; i < result->rows; i++) {
    for (int j = 0; j < result->columns; j++) {
      result->matrix[i][j] = A->matrix[j][i];
    }
  }

  return creation_status;
}
