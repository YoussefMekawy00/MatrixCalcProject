// test_operators.cpp - P4: +  -  *  T  ^

#include <iostream>
#include "Complex.h"
#include "Matrix.h"
#include "MatrixOps.h"
using namespace std;

// Static so the 100x100 matrices don't overflow the stack
static Matrix A, B, R, Expected;

void fillMatrix(Matrix& m, int rows, int cols, const Complex values[]) {
    m.setSize(rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            m.setElement(i, j, values[i * cols + j]);
        }
    }
}

void printNumber(Complex z) {
    float re = z.getReal() + 0.0f;  // turns -0 into 0
    float im = z.getImag() + 0.0f;

    if (im == 0) cout << re;
    else if (re == 0) cout << im << "i";
    else if (im > 0) cout << re << "+" << im << "i";
    else cout << re << im << "i";
}

void printMatrix(const Matrix& m) {
    cout << "[";
    for (int r = 0; r < m.getRows(); r++) {
        if (r > 0) cout << ";";
        for (int c = 0; c < m.getCols(); c++) {
            if (c > 0) cout << " ";
            printNumber(m.getElement(r, c));
        }
    }
    cout << "]";
}

bool matricesEqual(const Matrix& a, const Matrix& b) {
    if (a.getRows() != b.getRows() || a.getCols() != b.getCols()) return false;
    for (int r = 0; r < a.getRows(); r++) {
        for (int c = 0; c < a.getCols(); c++) {
            if (!a.getElement(r, c).isEqual(b.getElement(r, c))) return false;
        }
    }
    return true;
}

void checkResult(const char* name, bool ok, const Matrix& actual, const Matrix& expected) {
    cout << name << endl;
    cout << "Expected: ";
    printMatrix(expected);
    cout << endl;
    cout << "Actual:   ";
    if (ok) printMatrix(actual);
    else cout << "ERROR";
    cout << endl;
    if (ok && matricesEqual(actual, expected)) cout << "PASS" << endl << endl;
    else cout << "FAIL" << endl << endl;
}

void checkError(const char* name, bool ok) {
    cout << name << endl;
    cout << "Expected: ERROR" << endl;
    cout << "Actual:   " << (ok ? "NOT ERROR" : "ERROR") << endl;
    if (!ok) cout << "PASS" << endl << endl;
    else cout << "FAIL" << endl << endl;
}

int main() {
    // 1. Add (project example 1)
    Complex a1[] = { 1, -2.5f, 3, 4, 5.25f, 6, 7, 8, 9.12f };
    Complex b1[] = { 3, 4.2f, 10.2f, 12, -1, 0, 67, 2, 13 };
    Complex e1[] = { 4, 1.7f, 13.2f, 16, 4.25f, 6, 74, 10, 22.12f };
    fillMatrix(A, 3, 3, a1);
    fillMatrix(B, 3, 3, b1);
    fillMatrix(Expected, 3, 3, e1);
    checkResult("Add", addMatrices(A, B, R), R, Expected);

    // 2. Subtract
    Complex a2[] = { 1, 2, 3, 4 };
    Complex b2[] = { 5, 6, 7, 8 };
    Complex e2[] = { -4, -4, -4, -4 };
    fillMatrix(A, 2, 2, a2);
    fillMatrix(B, 2, 2, b2);
    fillMatrix(Expected, 2, 2, e2);
    checkResult("Subtract", subtractMatrices(A, B, R), R, Expected);

    // 3. Multiply
    Complex e3[] = { 19, 22, 43, 50 };
    fillMatrix(Expected, 2, 2, e3);
    checkResult("Multiply", multiplyMatrices(A, B, R), R, Expected);

    // 4. Multiply with complex numbers: (1+2i)(3+i) = 1+7i
    Complex c1[] = { Complex(1, 2) };
    Complex c2[] = { Complex(3, 1) };
    Complex ec[] = { Complex(1, 7) };
    fillMatrix(A, 1, 1, c1);
    fillMatrix(B, 1, 1, c2);
    fillMatrix(Expected, 1, 1, ec);
    checkResult("Complex multiply", multiplyMatrices(A, B, R), R, Expected);

    // 5. Transpose (project example 3)
    Complex p[] = { 1, -2.5f, 4, 5.2f };
    Complex et[] = { 1, 4, -2.5f, 5.2f };
    fillMatrix(A, 2, 2, p);
    fillMatrix(Expected, 2, 2, et);
    checkResult("Transpose", transposeMatrix(A, R), R, Expected);

    // 6. Power (project example 2)
    Complex ep[] = { -9, -15.5f, 24.8f, 17.04f };
    fillMatrix(Expected, 2, 2, ep);
    checkResult("Power", powerMatrix(A, 2, R), R, Expected);

    // 7. Error cases
    Complex w[] = { 1, 2, 3, 4, 5, 6 };
    fillMatrix(A, 2, 2, a2);
}