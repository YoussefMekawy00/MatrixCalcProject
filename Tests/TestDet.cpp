#include <iostream>
#include "Matrix.h"
#include "Complex.h"
#include "Determinant.h"

using namespace std;

int main() {

    Matrix m(2, 2);

    m.setElement(0, 0, Complex(1));
    m.setElement(0, 1, Complex(2));
    m.setElement(1, 0, Complex(3));
    m.setElement(1, 1, Complex(4));

    Complex expected(-2, 0);
    Complex actual;

    if (!calculateDeterminant(m, actual)) {
        cout << "FAIL" << endl;
        return 0;
    }

    cout << "Expected determinant: "
        << expected.getReal() << endl;

    cout << "Actual determinant:   "
        << actual.getReal() << endl;

    if (actual.isEqual(expected))
        cout << "PASS" << endl;
    else
        cout << "FAIL" << endl;

    return 0;
}
