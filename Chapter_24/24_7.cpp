#include <iostream>
#include <vector>
#include <stdexcept>
#include <cmath>
#include <algorithm>
#include <string>

/*
4. Get the Gaussian elimination program to work; that is, complete it, get it to
compile, and test it with a simple example.
*/

/*
5. Try the Gaussian elimination program with A=={ {0 1} {1 0} } and b=={ 5 6 } and
watch it fail. Then, try elim_with_partial_pivot().
*/

/*
6. In the Gaussian elimination example, replace the vector operations dot_product
() and scale_and_add() with loops.
Test, and comment on the clarity of the code.
*/

/*
7. Rewrite the Gaussian elimination program without using the Matrix library; that
is, use built-in arrays or vectors instead of Matrixes.
*/

using Index = std::ptrdiff_t;
using Matrix = std::vector<std::vector<double>>;
using Vector = std::vector<double>;

struct Elim_failure : std::runtime_error {
    Elim_failure(Index i) : std::runtime_error("Elimination failure at row " + std::to_string(i)) {}
};

struct Back_subst_failure : std::runtime_error {
    Back_subst_failure(Index i) : std::runtime_error("Back substitution failure at row " + std::to_string(i)) {}
};

void classical_elimination(Matrix& A, Vector& b) {
    const Index n = static_cast<Index>(A.size());

    for (Index j = 0; j < n; ++j) {
        const double pivot = A[j][j];
        if (pivot == 0) throw Elim_failure(j);

        for (Index i = j + 1; i < n; ++i) {
            const double mult = A[i][j] / pivot;

            for (Index k = j; k < n; ++k) {
                A[i][k] -= mult * A[j][k];
            }
            b[i] -= mult * b[j];
        }
    }
}

void elim_with_partial_pivot(Matrix& A, Vector& b) {
    const Index n = static_cast<Index>(A.size());

    for (Index j = 0; j < n; ++j) {
        Index pivot_row = j;

        for (Index k = j + 1; k < n; ++k) {
            if (std::abs(A[k][j]) > std::abs(A[pivot_row][j])) {
                pivot_row = k;
            }
        }

        if (pivot_row != j) {
            std::swap(A[j], A[pivot_row]);
            std::swap(b[j], b[pivot_row]);
        }

        const double pivot = A[j][j];
        if (pivot == 0) throw Elim_failure(j);

        for (Index i = j + 1; i < n; ++i) {
            const double mult = A[i][j] / pivot;

            for (Index k = j; k < n; ++k) {
                A[i][k] -= mult * A[j][k];
            }
            b[i] -= mult * b[j];
        }
    }
}

Vector back_substitution(const Matrix& A, const Vector& b) {
    const Index n = static_cast<Index>(A.size());
    Vector x(n, 0.0);

    for (Index i = n - 1; i >= 0; --i) {
        double dot_prod = 0.0;
        for (Index j = i + 1; j < n; ++j) {
            dot_prod += A[i][j] * x[j];
        }

        double s = b[i] - dot_prod;

        if (double m = A[i][i]) {
            x[i] = s / m;
        }
        else {
            throw Back_subst_failure(i);
        }
    }
    return x;
}

Vector solve_classical(Matrix A, Vector b) {
    classical_elimination(A, b);
    return back_substitution(A, b);
}

Vector solve_partial_pivot(Matrix A, Vector b) {
    elim_with_partial_pivot(A, b);
    return back_substitution(A, b);
}

void print_vector(const Vector& v) {
    std::cout << "{ ";
    for (double val : v) std::cout << val << ' ';
    std::cout << "}";
}

void print_matrix(const Matrix& M) {
    std::cout << "{\n";
    for (const auto& row : M) {
        std::cout << "  ";
        print_vector(row);
        std::cout << "\n";
    }
    std::cout << "}";
}

int main() {
    Matrix A = {
        { 0, 1 },
        { 1, 0 }
    };
    Vector b = { 5, 6 };

    std::cout << "Matrix A:\n";
    print_matrix(A);
    std::cout << "\n\nVector b: ";
    print_vector(b);
    std::cout << "\n\n";

    std::cout << "--- Classical Elimination ---\n";
    try {
        Vector x1 = solve_classical(A, b);
        std::cout << "Solution x: ";
        print_vector(x1);
        std::cout << "\n";
    }
    catch (const std::exception& e) {
        std::cerr << "Expected failure: " << e.what() << "\n\n";
    }

    std::cout << "--- Partial Pivoting Elimination ---\n";
    try {
        Vector x2 = solve_partial_pivot(A, b);
        std::cout << "Solution x: ";
        print_vector(x2);
        std::cout << "\n";

        std::cout << "Verification (A * x): { ";
        for (Index i = 0; i < static_cast<Index>(A.size()); ++i) {
            double row_dot = 0.0;
            for (Index j = 0; j < static_cast<Index>(A[i].size()); ++j) {
                row_dot += A[i][j] * x2[j];
            }
            std::cout << row_dot << ' ';
        }
        std::cout << "}\n";
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
    }

    return 0;
}