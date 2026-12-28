#pragma once
#include "Complex.h"
#include "Matrix.h"

// P4: Operators  +  -  *  T  ^
// Usage: #include "MatrixOps.h"
// Each function returns false if the operation is not allowed,
// so main() can print ERROR.

inline bool addMatrices(const Matrix& a, const Matrix& b, Matrix& result) {
    if (!a.canAdd(b)) return false;

    result.setSize(a.getRows(), a.getCols());
    for (int i = 0; i < a.getRows(); i++) {
        for (int j = 0; j < a.getCols(); j++) {
            result.setElement(i, j, a.getElement(i, j).add(b.getElement(i, j)));
        }
    }
    return true;
}

inline bool subtractMatrices(const Matrix& a, const Matrix& b, Matrix& result) {
    if (!a.canSubtract(b)) return false;

    result.setSize(a.getRows(), a.getCols());
    for (int i = 0; i < a.getRows(); i++) {
        for (int j = 0; j < a.getCols(); j++) {
            result.setElement(i, j, a.getElement(i, j).sub(b.getElement(i, j)));
        }
    }
    return true;
}

inline bool multiplyMatrices(const Matrix& a, const Matrix& b, Matrix& result) {
    if (!a.canMultiply(b)) return false;

    // temp keeps the answer correct even if result is the same object as a or b
    Matrix temp(a.getRows(), b.getCols());
    for (int i = 0; i < a.getRows(); i++) {
        for (int j = 0; j < b.getCols(); j++) {
            Complex sum;  // starts at 0
            for (int k = 0; k < a.getCols(); k++) {
                sum = sum.add(a.getElement(i, k).mul(b.getElement(k, j)));
            }
            temp.setElement(i, j, sum);
        }
    }
    result = temp;
    return true;
}

inline bool transposeMatrix(const Matrix& a, Matrix& result) {
    if (a.getRows() == 0) return false;

    Matrix temp(a.getCols(), a.getRows());
    for (int i = 0; i < a.getRows(); i++) {
        for (int j = 0; j < a.getCols(); j++) {
            temp.setElement(j, i, a.getElement(i, j));
        }
    }
    result = temp;
    return true;
}

inline bool powerMatrix(const Matrix& a, int x, Matrix& result) {
    if (!a.canPower() || x < 1) return false;

    // Repeated squaring: about log2(x) steps instead of x steps
    Matrix base = a;
    Matrix answer = a;
    x--;  // answer already holds one copy of a
    while (x > 0) {
        if (x % 2 == 1) multiplyMatrices(answer, base, answer);
        x /= 2;
        if (x > 0) multiplyMatrices(base, base, base);
    }
    result = answer;
    return true;
}
