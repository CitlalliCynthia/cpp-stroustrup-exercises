#include "Matrix.h"
#include "MatrixIO.h"
#include <stdexcept>
#include <iostream>

/*
12. Implement
Matrix<double> operator*(Matrix<double,2>&,Matrix<double>&);
and
Matrix<double,N> operator+(Matrix<double,N>&,Matrix<double,N>&)
If you need to, look up the mathematical definitions in a textbook.
*/

using Numeric_lib::Index;
//typedef Numeric_lib::Matrix<double, 2> Matrix;
//typedef Numeric_lib::Matrix<double, 1> Vector;

Numeric_lib::Matrix<double> operator*(const Numeric_lib::Matrix<double, 2>& a, const Numeric_lib::Matrix<double>& b) {
    
    if (a.dim2() != b.dim1()) throw std::runtime_error("Incompatible dimensions for Matrix * Vector");

    Numeric_lib::Matrix<double> result(a.dim1());
    
    for (Index i = 0; i < result.dim1(); ++i) {
        result(i) = dot_product(a[i], b);
    }
    
    return result;
}

template<int N>
Numeric_lib::Matrix<double, N> operator+(const Numeric_lib::Matrix<double, N>& a, const Numeric_lib::Matrix<double, N>& b) {

    
    if (a.size() != b.size()) {
        throw std::runtime_error("Incompatible dimensions.");
    }

    Numeric_lib::Matrix<double, N> result = a;
    
    double* p_res = result.data();
    const double* p_b = b.data();

    for (Numeric_lib::Index i = 0; i < result.size(); ++i) {
        p_res[i] += p_b[i];
    }

    return result;
}

int main()
{
    try {
        double m_init[2][3] = {
            {1, 2, 3},
            {4, 5, 6}
        };
        Numeric_lib::Matrix<double, 2> M(m_init);

        double u_init[3] = { 10, 20, 30 };
        Numeric_lib::Matrix<double> u(u_init);

        Numeric_lib::Matrix<double> res_mult = M * u;
        // 0: 1*10 + 2*20 + 3*30 = 140
        // 1: 4*10 + 5*20 + 6*30 = 320
        std::cout << "M * u = " << res_mult << '\n';

        double a_init[2][2] = { {1, 2}, {3, 4} };
        double b_init[2][2] = { {10, 20}, {30, 40} };
        Numeric_lib::Matrix<double, 2> A(a_init);
        Numeric_lib::Matrix<double, 2> B(b_init);

        Numeric_lib::Matrix<double, 2> res_sum2D = A + B;
        // Result: { {11, 22}, {33, 44} }
        std::cout << "A + B =\n" << res_sum2D << '\n';

        Numeric_lib::Matrix<double> v_sum = u + u;
        // Result: { 20, 40, 60 }
        std::cout << "u + u = " << v_sum << '\n';
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
    }

    return 0;
}