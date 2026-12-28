#pragma once
#include "Matrix.h"

bool calculateDeterminant(const Matrix& m, Complex& out) {
    if (!m.canDeterminant()) {
        return false;
    }

    int n = m.getRows();
    Matrix temp = m;
    Complex det(1, 0);

    for (int i = 0; i < n; i++) {
        int pivot = i;

        for (int j = i + 1; j < n; j++) {
            if (temp.getElement(j, i).magnitude() >
                temp.getElement(pivot, i).magnitude()) {
                pivot = j;
            }
        }

        if (temp.getElement(pivot, i).isZero()) {
            out = Complex(0, 0);
            return true;
        }

        if (pivot != i) {
            for (int j = 0; j < n; j++) {
                Complex x = temp.getElement(i, j);
                Complex y = temp.getElement(pivot, j);

                temp.setElement(i, j, y);
                temp.setElement(pivot, j, x);
            }

            det = det.mul(Complex(-1, 0));
        }

        Complex p = temp.getElement(i, i);
        det = det.mul(p);

        for (int j = i + 1; j < n; j++) {
            Complex factor = temp.getElement(j, i).div(p);

            for (int k = i + 1; k < n; k++) {
                Complex x = factor.mul(temp.getElement(i, k));

                temp.setElement(j, k,
                    temp.getElement(j, k).sub(x));
            }

            temp.setElement(j, i, Complex(0, 0));
        }
    }

    out = det;
    return true;
}
