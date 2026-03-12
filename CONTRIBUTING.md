# Contributing to s21_matrix

Thank you for your interest in contributing! Here's how to get started.

## Getting Started

1. **Fork** the repository and clone your fork locally.
2. Create a feature branch:
   ```bash
   git checkout -b feature/your-feature-name
   ```
3. Make your changes.
4. Run the tests:
   ```bash
   cd src && make test
   ```
5. Open a **Pull Request** with a clear description of what you changed and why.

## Code Style

This project follows the [Google C++ Style Guide](https://google.github.io/styleguide/cppguide.html) adapted for C.

- Use `snake_case` for all function and variable names.
- Use the `s21_` prefix for all public API functions.
- Always validate input pointers (NULL, zero rows/cols) before any computation.
- Return the appropriate error code (`0`, `1`, `2`) from every function.

## Testing Requirements

- All new operations must have unit tests using the [Check](https://libcheck.github.io/check/) framework.
- Cover ≥ 80% of each new function (verify with `make gcov_report`).
- Include tests for:
  - Square and rectangular matrices
  - 1×1 matrices (degenerate case)
  - NULL and invalid input
  - Singular matrices (for `s21_determinant` and `s21_inverse_matrix`)
  - Floating-point precision (results accurate to 6 decimal places)
- Ensure that `s21_remove_matrix` is called for every matrix created in a test — no leaks.

## Reporting Issues

If you find a bug:
1. Check that it hasn't already been reported in [Issues](../../issues).
2. Open a new issue with:
   - The exact matrix dimensions and element values that trigger the bug
   - Expected vs actual result
   - Your OS and compiler version

## License

By contributing, you agree that your contributions will be licensed under the MIT License.
