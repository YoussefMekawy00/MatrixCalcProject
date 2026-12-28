// Test main for P3: printing and power input check
#include <sstream>
#include <iostream>
// rename the main in main.cpp so this file can have its own main
#include "Printing.h"
#include "Matrix.h"
#include "Complex.h"
using namespace std;

int failed = 0;

void check(const char* name, bool passed) {
    cout << name << ": " << (passed ? "PASS" : "FAIL") << endl;
    if (!passed) failed++;
}

// returns the text that printNumber prints
string numberText(Complex z) {
    ostringstream out;
    streambuf* screen = cout.rdbuf(out.rdbuf());
    printNumber(z);
    cout.rdbuf(screen);
    return out.str();
}

// returns the text that printMatrix prints
string matrixText(const Matrix& m) {
    ostringstream out;
    streambuf* screen = cout.rdbuf(out.rdbuf());
    printMatrix(m);
    cout.rdbuf(screen);
    return out.str();
}

// gives readPower a sample input as if the user typed it
bool powerAccepted(string input) {
    istringstream sample(input);
    streambuf* keyboard = cin.rdbuf(sample.rdbuf());
    int p;
    bool ok = readPower(p);
    cin.rdbuf(keyboard);
    return ok;
}

int main() {
    check("Real number", numberText(Complex(5, 0)) == "5");
    check("Imaginary number", numberText(Complex(0, 2)) == "2i");
    check("Complex number", numberText(Complex(3, 4)) == "3+4i");
    check("Negative imaginary", numberText(Complex(3, -4)) == "3-4i");
    check("Minus zero", numberText(Complex(-0.0f, 0)) == "0");

    static Matrix m(2, 2);
    m.setElement(0, 0, Complex(1, 0));
    m.setElement(0, 1, Complex(2, 0));
    m.setElement(1, 0, Complex(3, 0));
    m.setElement(1, 1, Complex(4, 0));
    check("Matrix format", matrixText(m) == "[1 2;3 4]\n");

    check("Power 3", powerAccepted("3"));
    check("Power zero error", !powerAccepted("0"));
    check("Power negative error", !powerAccepted("-2"));
    check("Power float error", !powerAccepted("1.5"));
    check("Power letter error", !powerAccepted("a"));

    cout << "Failed tests: " << failed << endl;
    return failed == 0 ? 0 : 1;
}