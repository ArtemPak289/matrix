#include "s21_matrix.h"

int s21_check_matrix(matrix_t *A) {
  if (A == NULL) {
    return INCORRECT_MATRIX;
  }
  if (A->rows <= 0 || A->columns <= 0 || !A->matrix) return INCORRECT_MATRIX;
  for (int i = 0; i < A->rows; ++i)
    if (!A->matrix[i]) return INCORRECT_MATRIX;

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
  if (s21_check_matrix(A) || !result || result == A || row_to_ignore < 0 ||
      column_to_ignore < 0 || row_to_ignore >= A->rows ||
      column_to_ignore >= A->columns)
    return INCORRECT_MATRIX;
  int creation_status = 0;
  if (s21_is_one(A)) {
    creation_status = s21_create_matrix(A->rows, A->columns, result);

    if (!creation_status) result->matrix[0][0] = 1;
  } else {
    creation_status = s21_create_matrix(A->rows - 1, A->columns - 1, result);
    if (creation_status) return creation_status;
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

  if (result == A) return INCORRECT_MATRIX;
  int creation_status = s21_create_matrix(A->rows, A->columns, result);
  if (creation_status) return creation_status;

  matrix_t minor_matrix = {0};

  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      double determinant = 0;
      int status = s21_minor(A, i, j, &minor_matrix);
      if (!status) status = s21_determinant(&minor_matrix, &determinant);
      s21_remove_matrix(&minor_matrix);
      if (status) {
        s21_remove_matrix(result);
        return status;
      }
      result->matrix[i][j] = determinant * ((i + j) % 2 == 0 ? 1 : -1);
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
  if (!result->matrix) {
    *result = (matrix_t){0};
    return INCORRECT_MATRIX;
  }

  for (int i = 0; i < rows; i++) {
    result->matrix[i] = (double *)calloc(columns, sizeof(double));

    if (result->matrix[i] == NULL) {
      s21_remove_matrix(result);
      return INCORRECT_MATRIX;
    }
  }

  return OK;
}

// Partial pivoting keeps elimination cubic and leaves the input untouched.
// For an inverse, apply the same row operations to the identity matrix.
static int eliminate(matrix_t *a, double *det, matrix_t *inverse) {
  matrix_t work;
  int n = a->rows;
  int status = s21_create_matrix(n, n, &work);
  if (status) return status;
  if (inverse && s21_create_matrix(n, n, inverse)) {
    s21_remove_matrix(&work);
    return INCORRECT_MATRIX;
  }
  for (int i = 0; i < n; i++) {
    if (inverse) inverse->matrix[i][i] = 1;
    for (int j = 0; j < n; j++) work.matrix[i][j] = a->matrix[i][j];
  }
  double **w = work.matrix;
  double **v = inverse ? inverse->matrix : NULL;
  long double product = 1;
  for (int k = 0; k < n; k++) {
    int pivot = k;
    for (int i = k + 1; i < n; i++)
      if (fabs(w[i][k]) > fabs(w[pivot][k])) pivot = i;
    if (w[pivot][k] == 0) {
      product = 0;
      if (inverse) {
        s21_remove_matrix(inverse);
        status = CALCULATION_ERROR;
      }
      break;
    }
    if (pivot != k) {
      double *row = w[pivot];
      w[pivot] = w[k];
      w[k] = row;
      product = -product;
      if (v) {
        row = v[pivot];
        v[pivot] = v[k];
        v[k] = row;
      }
    }
    double diag = w[k][k];
    if (det) product *= diag;
    if (v)
      for (int j = 0; j < n; j++) v[k][j] /= diag;
    for (int i = v ? 0 : k + 1; i < n; i++) {
      if (i == k) continue;
      double factor = w[i][k] / diag;
      for (int j = k + 1; j < n; j++) w[i][j] -= factor * w[k][j];
      if (v)
        for (int j = 0; j < n; j++) v[i][j] -= w[i][k] * v[k][j];
      w[i][k] = 0;
    }
    if (v)
      for (int j = k + 1; j < n; j++) w[k][j] /= diag;
  }
  s21_remove_matrix(&work);
  if (det) *det = (double)product;
  return status;
}

int s21_determinant(matrix_t *A, double *result) {
  if (!result || s21_check_matrix(A)) return INCORRECT_MATRIX;
  if (A->rows != A->columns) return CALCULATION_ERROR;
  if (A->rows == 1) {
    *result = A->matrix[0][0];
    return OK;
  }
  if (A->rows == 2) {
    *result =
        A->matrix[0][0] * A->matrix[1][1] - A->matrix[0][1] * A->matrix[1][0];
    return OK;
  }
  return eliminate(A, result, NULL);
}

int s21_eq_matrix(matrix_t *A, matrix_t *B) {
  if (s21_check_matrix(A) || s21_check_matrix(B)) return FAILURE;
  if (A->rows != B->rows || A->columns != B->columns) return FAILURE;

  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      if (!(fabs(A->matrix[i][j] - B->matrix[i][j]) <= EPSILON)) {
        return FAILURE;
      }
    }
  }

  return SUCCESS;
}

int s21_inverse_matrix(matrix_t *A, matrix_t *result) {
  if (s21_check_matrix(A)) return INCORRECT_MATRIX;
  if (s21_check_calculation_errors_one(A)) return CALCULATION_ERROR;

  if (!result || result == A) return INCORRECT_MATRIX;
  return eliminate(A, NULL, result);
}

int s21_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  if (s21_check_matrix(A) || s21_check_matrix(B) || result == B)
    return INCORRECT_MATRIX;

  if (A->columns != B->rows) return CALCULATION_ERROR;

  if (result == A) return INCORRECT_MATRIX;
  int creation_status = s21_create_matrix(A->rows, B->columns, result);
  if (creation_status) return creation_status;

  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < result->columns; j++) {
      double temp = 0.0;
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

  if (result == A) return INCORRECT_MATRIX;
  int creation_status = s21_create_matrix(A->rows, A->columns, result);
  if (creation_status) return creation_status;

  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      result->matrix[i][j] = number * A->matrix[i][j];
    }
  }

  return creation_status;
}

void s21_remove_matrix(matrix_t *A) {
  if (A && A->matrix) {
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
  if (s21_check_matrix(A) || s21_check_matrix(B) || result == B)
    return INCORRECT_MATRIX;
  if (s21_check_calculation_errors(A, B)) return CALCULATION_ERROR;

  if (result == A) return INCORRECT_MATRIX;
  int creation_status = s21_create_matrix(A->rows, A->columns, result);
  if (creation_status) return creation_status;

  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      result->matrix[i][j] = A->matrix[i][j] - B->matrix[i][j];
    }
  }

  return creation_status;
}

int s21_sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  if (s21_check_matrix(A) || s21_check_matrix(B) || result == B)
    return INCORRECT_MATRIX;
  if (s21_check_calculation_errors(A, B)) return CALCULATION_ERROR;

  if (result == A) return INCORRECT_MATRIX;
  int creation_status = s21_create_matrix(A->rows, A->columns, result);
  if (creation_status) return creation_status;

  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      result->matrix[i][j] = A->matrix[i][j] + B->matrix[i][j];
    }
  }

  return creation_status;
}

int s21_transpose(matrix_t *A, matrix_t *result) {
  if (s21_check_matrix(A)) return INCORRECT_MATRIX;

  if (result == A) return INCORRECT_MATRIX;
  int creation_status = s21_create_matrix(A->columns, A->rows, result);
  if (creation_status) return creation_status;

  for (int i = 0; i < result->rows; i++) {
    for (int j = 0; j < result->columns; j++) {
      result->matrix[i][j] = A->matrix[j][i];
    }
  }

  return creation_status;
}
