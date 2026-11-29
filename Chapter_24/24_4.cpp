#include "Matrix.h"
#include "MatrixIO.h"
#include <iostream>
#include <stdexcept>
#include <cmath>
#include <algorithm>

using Numeric_lib::Index;

/*
4. Get the Gaussian elimination program to work; that is, complete it, get it to
compile, and test it with a simple example.
*/

using Matrix = Numeric_lib::Matrix<double, 2>;
using Vector = Numeric_lib::Matrix<double, 1>;

struct Elim_failure : std::runtime_error {
    Elim_failure(Index i) : std::runtime_error("Elimination failure at row " + std::to_string(i)) {}
};

struct Back_subst_failure : std::runtime_error {
    Back_subst_failure(Index i) : std::runtime_error("Back substitution failure at row " + std::to_string(i)) {}
};

void elim_with_partial_pivot(Matrix& A, Vector& b) {
    const Index n = A.dim1();

    for (Index j = 0; j < n; ++j) {
        Index pivot_row = j;

        for (Index k = j + 1; k < n; ++k) {
            if (std::abs(A(k, j)) > std::abs(A(pivot_row, j))) {
                pivot_row = k;
            }
        }

        if (pivot_row != j) {
            A.swap_rows(j, pivot_row);
            std::swap(b(j), b(pivot_row));
        }

        for (Index i = j + 1; i < n; ++i) {
            const double pivot = A(j, j);
            if (pivot == 0) throw Elim_failure(j);
            const double mult = A(i, j) / pivot;
            A[i].slice(j) = Numeric_lib::scale_and_add(A[j].slice(j), -mult, A[i].slice(j));
            b(i) -= mult * b(j);
        }
    }
}

Vector back_substitution(const Matrix& A, const Vector& b) {
    const Index n = A.dim1();
    Vector x(n);

    for (Index i = n - 1; i >= 0; --i) {
        double s = b(i) - Numeric_lib::dot_product(A[i].slice(i + 1), x.slice(i + 1));

        if (double m = A(i, i)) {
            x(i) = s / m;
        }
        else {
            throw Back_subst_failure(i);
        }
    }
    return x;
}

Vector classical_gaussian_elimination(Matrix A, Vector b) {
    elim_with_partial_pivot(A, b);
    return back_substitution(A, b);
}

int main() {
    try {
        double a_init[3][3] = {
            {  2,  1, -1 },
            { -3, -1,  2 },
            { -2,  1,  2 }
        };
        Matrix A(a_init);

        double b_init[3] = { 8, -11, -3 };
        Vector b(b_init);

        std::cout << "Matrix A:\n" << A << "\n\n";
        std::cout << "Vector b: " << b << "\n\n";

        Vector x = classical_gaussian_elimination(A, b);

        std::cout << "Solution x: " << x << "\n";

        std::cout << "Verification (A * x): { ";
        for (Index i = 0; i < A.dim1(); ++i) {
            std::cout << Numeric_lib::dot_product(A[i], x) << ' ';
        }
        std::cout << "}\n";
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
    }
}