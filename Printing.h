#pragma once
#include "MatrixOps.h"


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
    cout << "]" << endl;
}

bool readMatrix(Matrix& m) {
    string line;
    getline(cin, line);
    return MatrixParser::parseMatrix(line, m);
}

// the power must be a positive whole number
bool readPower(int& p) {
    string line;
    getline(cin, line);
    line = MatrixParser::trim(line);
    if (line.empty() || line.size() > 6) return false;
    for (char ch : line) {
        if (ch < '0' || ch > '9') return false;
    }
    p = stoi(line);
    return p > 0;
}