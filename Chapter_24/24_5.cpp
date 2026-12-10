#include "Matrix.h"
#include "MatrixIO.h"
#include <iostream>
#include <stdexcept>
#include <random>
#include <string>

/*
4. Get the Gaussian elimination program to work; that is, complete it, get it to
compile, and test it with a simple example.
*/

/*
5. Try the Gaussian elimination program with A=={ {0 1} {1 0} } and b=={ 5 6 } and
watch it fail. Then, try elim_with_partial_pivot().
*/

using Numeric_lib::Index;
typedef Numeric_lib::Matrix<double, 2> Matrix;
typedef Numeric_lib::Matrix<double, 1> Vector;

Vector operator*(const Matrix& m, const Vector& u)
{
    const Index n = m.dim1();
    Vector v(n);
    for (Index i = 0; i < n; ++i) v(i) = dot_product(m[i], u);
    return v;
}

int randint(int min, int max)
{
    static std::default_random_engine ran;
    return std::uniform_int_distribution<>{min, max}(ran);
}
int randint(int max)
{
    return randint(0, max);
}

struct Elim_failure : public std::runtime_error {
    Elim_failure(Index i)
        : std::runtime_error("Elimination failure at row " + std::to_string(i)) {};
};

struct Back_subst_failure : public std::runtime_error {
    Back_subst_failure(Index i)
        : std::runtime_error("Back substitution failure at row " + std::to_string(i)) {};
};


void elim_with_partial_pivot(Matrix& A, Vector& b)
{
    const Index n = A.dim1();
    for (Index j = 0; j < n; ++j) {
        Index pivot_row = j;
        // look for a suitable pivot:
        for (Index k = j + 1; k < n; ++k)
            if (abs(A(k, j)) > abs(A(pivot_row, j))) pivot_row = k;
        // swap the rows if we found a better pivot:
        if (pivot_row != j) {
            A.swap_rows(j, pivot_row);
            std::swap(b(j), b(pivot_row));
        }
        // elimination:
        for (Index i = j + 1; i < n; ++i) {
            const double pivot = A(j, j);
            if (pivot == 0) throw std::runtime_error("can't solve: pivot==0");
            const double mult = A(i, j) / pivot;
            A[i].slice(j) = scale_and_add(A[j].slice(j), -mult, A[i].slice(j));
            b(i) -= mult * b(j);
        }
    }
}

void classical_elimination(Matrix& A, Vector& b)
{
    const Index n = A.dim1();
    // traverse from 1st column to the next-to-last
    // filling zeros into all elements under the diagonal:
    for (Index j = 0; j < n - 1; ++j) {
        const double pivot = A(j, j);
        if (pivot == 0) throw Elim_failure(j);
        // fill zeros into each element under the diagonal of the ith row:
        for (Index i = j + 1; i < n; ++i) {
            const double mult = A(i, j) / pivot;
            A[i].slice(j) = scale_and_add(A[j].slice(j), -mult, A[i].slice(j));
            b(i) -= mult * b(j); // make the corresponding change to b
        }
    }
}

Vector back_substitution(const Matrix& A, const Vector& b)
{
    const Index n = A.dim1();
    Vector x(n);
    for (Index i = n - 1; i >= 0; --i) {
        double s = b(i) - dot_product(A[i].slice(i + 1), x.slice(i + 1));
        if (double m = A(i, i))
            x(i) = s / m;
        else
            throw Back_subst_failure(i);
    }
    return x;
}

Vector classical_gaussian_elimination(Matrix A, Vector b)
{
    classical_elimination(A, b);
    return back_substitution(A, b);
}

Vector partial_pivot_gaussian_elimination(Matrix A, Vector b)
{
    elim_with_partial_pivot(A, b);
    return back_substitution(A, b);
}

Matrix random_matrix(Index n) {

    const double MAX = 100;

    Matrix a(n, n);

    for (Index i = 0; i < n; ++i) {
        for (Index j = 0; j < n; ++j) {
            a(i, j) = randint(MAX);
        }
    }

    return a;
}

Vector random_vector(Index n) {

    const double MAX = 100;

    Vector a(n);

    for (Index i = 0; i < n; ++i) {
        a(i) = randint(MAX);
    }

    return a;
}

void solve_system()
{
    double a_init[2][2] = { {0, 1}, {1, 0} };
    Matrix A(a_init);

    double b_init[2] = { 5, 6 };
    Vector b(b_init);

    std::cout << "A = " << A << '\n';
    std::cout << "b = " << b << '\n';
    try {
        Vector x = partial_pivot_gaussian_elimination(A, b);
        std::cout << "Partial pivot elim solution is x = " << x << '\n';
        Vector v = A * x;
        std::cout << " A*x = " << v << '\n';
    }
    catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
    }
}


int main() {
    solve_system();
    return 0;
}