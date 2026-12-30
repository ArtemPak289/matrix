# 🔢 s21_matrix

> A high-performance matrix algebra library written in pure C11 — supporting creation, arithmetic, transpose, determinants, complements, and matrix inversion.

[![Language](https://img.shields.io/badge/language-C11-blue.svg)](https://en.wikipedia.org/wiki/C11_(C_standard_revision))
[![Standard](https://img.shields.io/badge/standard-POSIX.1--2017-lightgrey.svg)](https://pubs.opengroup.org/onlinepubs/9699919799/)
[![Style](https://img.shields.io/badge/style-Google%20C%2B%2B-orange.svg)](https://google.github.io/styleguide/cppguide.html)
[![License](https://img.shields.io/badge/license-MIT-green.svg)](LICENSE)

---

## Basis Lab · optional local demo

Run `python3 demo/server.py` from the repository root on Linux with Python 3.10+ and a C11 compiler (`cc`). Open [127.0.0.1:8211](http://127.0.0.1:8211/). The demo builds into a temporary directory, listens only on the loopback interface and uses no third-party Python packages. Press Ctrl+C to stop it.

Edit a square matrix of size 2 to 4. The page calls the compiled C functions for the inverse, determinant, transpose and square. Results on screen are rounded for display. Hover over a result cell for more digits.

## 📖 About

`s21_matrix` is a pet project implementing a complete matrix mathematics library in pure C. It provides a clean, well-tested API for all standard linear algebra operations on dynamically allocated matrices of any size — from simple element-wise arithmetic to determinant computation and matrix inversion.

The library is suitable for use in graphics engines, scientific computing, robotics, and any domain that needs fast, dependency-free matrix operations in C.

---

## ✨ Features

| Operation | Function |
|---|---|
| **Create** matrix | `s21_create_matrix(rows, cols, *result)` |
| **Destroy** matrix | `s21_remove_matrix(*A)` |
| **Compare** matrices | `s21_eq_matrix(*A, *B)` |
| **Add** matrices | `s21_sum_matrix(*A, *B, *result)` |
| **Subtract** matrices | `s21_sub_matrix(*A, *B, *result)` |
| **Multiply** by scalar | `s21_mult_number(*A, number, *result)` |
| **Multiply** matrices | `s21_mult_matrix(*A, *B, *result)` |
| **Transpose** | `s21_transpose(*A, *result)` |
| **Algebraic complements** | `s21_calc_complements(*A, *result)` |
| **Determinant** | `s21_determinant(*A, *result)` |
| **Inverse** | `s21_inverse_matrix(*A, *result)` |

### Return Codes

| Code | Meaning |
|---|---|
| `0` | OK |
| `1` | Error — incorrect matrix (NULL, zero dimensions, etc.) |
| `2` | Calculation error — mismatched sizes, singular matrix, etc. |

---

## 🏗️ Matrix Structure

Matrices are stored as dynamically allocated 2D arrays of `double`:

```c
typedef struct matrix_struct {
    double **matrix;  // 2D array of elements
    int rows;
    int columns;
} matrix_t;
```

Memory is managed manually — always call `s21_remove_matrix` after you're done with a matrix to avoid leaks.

---

## 🏗️ Project Structure

```
src/
├── s21_matrix.h            # Public API header & matrix_t struct definition
├── s21_matrix.c            # All matrix operations (create, remove, eq, sum, sub,
│                           #   mult, transpose, complements, determinant, inverse)
├── s21_matrix_tests.h      # Test suite header
├── s21_matrix_tests.c      # Unit tests (Check framework)
└── Makefile
```

---

## 🚀 Getting Started

### Prerequisites

- `gcc` (C11 support)
- `make`
- [`Check`](https://libcheck.github.io/check/) unit-testing library

On macOS:
```bash
brew install check
```

On Ubuntu/Debian:
```bash
sudo apt-get install check
```

### Build

```bash
cd src
make s21_matrix.a    # Build the static library
```

### Run Tests

```bash
make test
```

### Coverage Report

```bash
make gcov_report     # Generates an HTML gcov report
```

### Clean

```bash
make clean
```

---

## 🧪 Testing

Unit tests use the [Check](https://libcheck.github.io/check/) framework and validate **≥ 80%** line coverage for every function. Tests include:

- Square and rectangular matrices (including edge cases: 1×1, 1×n, n×1)
- Zero matrices, identity matrices, singular matrices
- Determinant and inverse accuracy to 6 decimal places
- Memory leak checks (no heap allocations left behind after `s21_remove_matrix`)

---

## 🧠 Key Implementation Notes

- **Dynamic allocation** — matrices use `calloc`-allocated `double**` arrays; all functions validate input pointers before touching memory.
- **Determinant algorithm** — Gaussian elimination with partial pivoting in O(n³) time and O(n²) extra space. Small matrices use direct formulas.
- **Inverse matrix** — Gauss-Jordan elimination with partial pivoting on a copy. A zero pivot after row selection returns error code `2`. Supply a separate output matrix.
- **Floating-point comparison** — `s21_eq_matrix` compares elements with a tolerance of `1e-7` (accurate to 6 decimal places as per the spec).
- **No external math libraries** — only `<math.h>` for `fabs`.

---

## 📐 Usage Example

```c
#include "s21_matrix.h"

int main(void) {
    matrix_t A, B, result;

    // Create two 3x3 matrices
    s21_create_matrix(3, 3, &A);
    s21_create_matrix(3, 3, &B);

    // Fill with values
    A.matrix[0][0] = 1.0;  A.matrix[0][1] = 2.0;  A.matrix[0][2] = 3.0;
    A.matrix[1][0] = 0.0;  A.matrix[1][1] = 4.0;  A.matrix[1][2] = 5.0;
    A.matrix[2][0] = 1.0;  A.matrix[2][1] = 0.0;  A.matrix[2][2] = 6.0;
    // ... (fill B similarly)

    // Multiply
    int code = s21_mult_matrix(&A, &B, &result);

    // Calculate determinant
    double det;
    s21_determinant(&A, &det);
    // det = -22.0

    // Find inverse
    matrix_t inv;
    s21_inverse_matrix(&A, &inv);

    // Clean up
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
    s21_remove_matrix(&result);
    s21_remove_matrix(&inv);

    return 0;
}
```

---

## 🔗 Applications

- **3D Graphics** — transformation matrices (translation, rotation, scaling), normal matrix computation
- **Linear Systems** — solving `Ax = b` via `x = A⁻¹b`
- **Machine Learning** — forward/backward pass in neural networks
- **Robotics** — forward kinematics, Jacobians

---

## 🤝 Contributing

Pull requests are welcome! See [CONTRIBUTING.md](CONTRIBUTING.md) for guidelines.

---

## 📜 License

This project is licensed under the MIT License — see the [LICENSE](LICENSE) file for details.
