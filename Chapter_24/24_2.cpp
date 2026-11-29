#include "Matrix.h"
#include "MatrixIO.h"
#include <iostream>

using namespace Numeric_lib;

/*
1. The function arguments f for a.apply(f) and apply(f,a) are different. Write a
triple() function for each and use each to triple the elements of an array { 1 2
3 4 5 }. Define a single triple() function that can be used for both a.apply
(triple) and apply(triple,a). Explain why it could be a bad idea to write every
function to be used by apply() that way.

2. Do exercise 1 again, but with function objects, rather than functions. Hint:
Matrix.h contains examples.
*/

struct Triple_inplace {
    void operator()(int& x) const {
        x *= 3;
    }
};

struct Triple_copy {
    int operator()(int x) const {
        return x * 3;
    }
};

struct Triple {
    int operator()(int& x) const {
        x *= 3;
        return x;
    }
};

int main() {
    int init[] = { 1, 2, 3, 4, 5 };
    Matrix<int> a(init);

    std::cout << "Original: " << a << '\n';

    Matrix<int> b = apply(Triple_copy(), a);
    std::cout << "apply(Triple_copy(), a) -> b: " << b << " (a remains the same: " << a << ")\n";

    a.apply(Triple_inplace());
    std::cout << "a.apply(Triple_inplace()) -> a: " << a << '\n';

    a = Matrix<int>(init);

    Matrix<int> c = apply(Triple(), a);
    std::cout << "apply(Triple(), a) -> c: " << c << '\n';

    a.apply(Triple());
    std::cout << "a.apply(Triple()) -> a: " << a << '\n';
}