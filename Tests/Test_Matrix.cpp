#include <iostream>
#include <string>
#include "Complex.h"
#include "Matrix.h"

using namespace std;

void printBoolTest(const string& name, bool expected, bool actual) {
    cout << name << " | Expected: " << expected << " | Actual: " << actual;
    if (expected == actual) {
        cout << " -> PASS" << endl;
    }
    else {
        cout << " -> FAIL" << endl;
    }
}

void printComplexTest(const string& name, const Complex& expected, const Complex& actual) {
    cout << name << " | Expected: (" << expected.getReal() << ", " << expected.getImag() << "i)"
        << " | Actual: (" << actual.getReal() << ", " << actual.getImag() << "i)";
    if (expected.isEqual(actual)) {
        cout << " -> PASS" << endl;
    }
    else {
        cout << " -> FAIL" << endl;
    }
}

int main() {
    cout << "=== Complex Class Tests ===" << endl;
    Complex c1(3.0f, 4.0f);
    Complex c2(1.0f, -2.0f);
    Complex zero;

    printBoolTest("Default isZero", true, zero.isZero());
    printBoolTest("Non-zero isZero", false, c1.isZero());
    printComplexTest("Add (3+4i)+(1-2i)", Complex(4.0f, 2.0f), c1.add(c2));
    printComplexTest("Sub (3+4i)-(1-2i)", Complex(2.0f, 6.0f), c1.sub(c2));
    printComplexTest("Mul (3+4i)*(1-2i)", Complex(11.0f, -2.0f), c1.mul(c2));
    printComplexTest("Div (3+4i)/(1-2i)", Complex(-1.0f, 2.0f), c1.div(c2));

    cout << "\n=== Matrix Class & Size Check Tests ===" << endl;
    Matrix A(2, 3);
    Matrix B(2, 3);
    Matrix C(3, 2);
    Matrix D(2, 2);
    Matrix Bad(150, 2);

    printBoolTest("SetElement valid (1,2)", true, A.setElement(1, 2, c1));
    printBoolTest("SetElement out-of-bounds (5,5)", false, A.setElement(5, 5, c1));
    printComplexTest("GetElement (1,2)", c1, A.getElement(1, 2));
    printBoolTest("Invalid size (150x2) rejected", true, Bad.getRows() == 0 && Bad.getCols() == 0);

    printBoolTest("A(2x3) canAdd B(2x3)", true, A.canAdd(B));
    printBoolTest("A(2x3) canAdd C(3x2)", false, A.canAdd(C));
    printBoolTest("A(2x3) canSubtract B(2x3)", true, A.canSubtract(B));
    printBoolTest("A(2x3) canMultiply C(3x2)", true, A.canMultiply(C));
    printBoolTest("A(2x3) canMultiply B(2x3)", false, A.canMultiply(B));
    printBoolTest("D(2x2) isSquare", true, D.isSquare());
    printBoolTest("A(2x3) isSquare", false, A.isSquare());
    printBoolTest("D(2x2) canPower", true, D.canPower());
    printBoolTest("A(2x3) canPower", false, A.canPower());
    printBoolTest("D(2x2) canDeterminant", true, D.canDeterminant());
    printBoolTest("D(2x2) canInverse", true, D.canInverse());
    printBoolTest("A(2x3) canDivide C(3x2) [C not square]", false, A.canDivide(C));
    printBoolTest("C(3x2) canDivide D(2x2) [D square & cols==rows]", true, C.canDivide(D));

    return 0;
}