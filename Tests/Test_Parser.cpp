// test_parser.cpp - P2: MatrixParser
// Matches the project's Parser.h, Matrix.h, Complex.h, and PDF Deliverable 2 style.
#include <iostream>
#include <string>
#include "Complex.h"
#include "Matrix.h"
#include "Parser.h"
using namespace std;

// Static so the 100x100 matrix doesn't overflow the stack
static Matrix M, Expected;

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

void checkValid(const char* name, const string& input, const Matrix& expected) {
    bool ok = MatrixParser::parseMatrix(input, M);
    cout << name << " | Input: " << input << endl;
    cout << "Expected: ";
    printMatrix(expected);
    cout << endl;
    cout << "Actual:   ";
    if (ok) printMatrix(M);
    else cout << "ERROR";
    cout << endl;

    if (ok && matricesEqual(M, expected)) cout << "PASS" << endl << endl;
    else cout << "FAIL" << endl << endl;
}

void checkError(const char* name, const string& input) {
    bool ok = MatrixParser::parseMatrix(input, M);
    cout << name << " | Input: " << input << endl;
    cout << "Expected: ERROR" << endl;
    cout << "Actual:   " << (ok ? "NOT ERROR" : "ERROR") << endl;

    if (!ok) cout << "PASS" << endl << endl;
    else cout << "FAIL" << endl << endl;
}

int main() {
    // 1. Valid real matrix (Example 3 input)
    Expected.setSize(2, 2);
    Expected.setElement(0, 0, Complex(1.0f, 0.0f));
    Expected.setElement(0, 1, Complex(-2.5f, 0.0f));
    Expected.setElement(1, 0, Complex(4.0f, 0.0f));
    Expected.setElement(1, 1, Complex(5.2f, 0.0f));
    checkValid("Real 2x2 matrix", "[1 -2.5;4 5.2]", Expected);

    // 2. Valid complex matrix
    Expected.setSize(2, 2);
    Expected.setElement(0, 0, Complex(1.0f, 2.0f));
    Expected.setElement(0, 1, Complex(0.0f, -3.0f));
    Expected.setElement(1, 0, Complex(0.0f, 1.0f));
    Expected.setElement(1, 1, Complex(4.0f, -1.5f));
    checkValid("Complex 2x2 matrix", "[1+2i -3i;i 4-1.5i]", Expected);

    // 3. Valid matrix with extra spaces & scientific notation
    Expected.setSize(1, 2);
    Expected.setElement(0, 0, Complex(10.0f, 0.0f));
    Expected.setElement(0, 1, Complex(0.5f, 0.0f));
    checkValid("Spaces & scientific notation", "  [  1e1   5e-1  ]  ", Expected);

    // 4. Error: inconsistent number of columns (Example 6 from project PDF)
    checkError("Unequal row lengths", "[1 -2.5 10;4 5.2]");

    // 5. Error: missing brackets
    checkError("Missing brackets", "1 2;3 4");

    // 6. Error: invalid character/token
    checkError("Invalid token", "[1 abc;3 4]");

    // 7. Error: empty matrix
    checkError("Empty matrix", "[]");

    return 0;
}