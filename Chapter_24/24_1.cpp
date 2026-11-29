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
*/

void triple_inplace(int& x) {
    x *= 3;
}

int triple_copy(int x) {
    return x * 3;
}

int triple(int& x) {
    x *= 3;
    return x;
}

int main() {
    int init[] = { 1, 2, 3, 4, 5 };
    Matrix<int> a(init);

    std::cout << "Original: " << a << '\n';

    Matrix<int> b = apply(triple_copy, a);
    std::cout << "apply(triple_copy, a) -> b: " << b << " (a remains the same: " << a << ")\n";

    a.apply(triple_inplace);
    std::cout << "a.apply(triple_inplace) -> a: " << a << '\n';

    a = Matrix<int>(init);

    Matrix<int> c = apply(triple, a);
    std::cout << "apply(triple, a) -> c: " << c << '\n';

    a.apply(triple);
    std::cout << "a.apply(triple) -> a: " << a << '\n';

    return 0;
}
