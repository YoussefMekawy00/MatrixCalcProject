// P3: Number and matrix printing, main, operator selection, power input check
// Operators:  +  -  *  /  ^  T  D  I
// printNumber / printMatrix print the result in the input format [1 2;3 4]
// readMatrix reads one line, readPower accepts positive integers only.
// main() picks the operation and prints ERROR if anything is not allowed.

#include <iostream>
#include <string>
#include "Parser.h"
#include "MatrixOps.h"
#include "Determinant.h"
#include "InvDiv.h"
using namespace std;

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

// static because Matrix is large
static Matrix A, B, R;

int main() {
    string op;
    bool ok = readMatrix(A);

    if (ok) {
        getline(cin, op);
        op = MatrixParser::trim(op);

        if (op == "+") ok = readMatrix(B) && addMatrices(A, B, R);
        else if (op == "-") ok = readMatrix(B) && subtractMatrices(A, B, R);
        else if (op == "*") ok = readMatrix(B) && multiplyMatrices(A, B, R);
        else if (op == "/") ok = readMatrix(B) && divideMatrix(A, B, R);
        else if (op == "T") ok = transposeMatrix(A, R);
        else if (op == "I") ok = inverseMatrix(A, R);
        else if (op == "^") {
            int p;
            ok = A.canPower() && readPower(p) && powerMatrix(A, p, R);
        }
        else if (op == "D") {
            Complex det;
            ok = calculateDeterminant(A, det);
            if (ok) {
                printNumber(det);
                cout << endl;
                return 0;
            }
        }
        else ok = false;
    }

    if (ok) printMatrix(R);
    else cout << "ERROR" << endl;
    return 0;
}
