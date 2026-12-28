#pragma once
#include "Matrix.h"
#include "MatrixOps.h"

// Inverse (I) and Divide (/)


//  Inverse of Matrix A 


/* To calculate the inverse of a matrix we have to use Gauss-Jordan elimination

     Steps of Gauss - Jordan elimination :

        1 - Get the augmented matrix [A | I] where I is the identity matrix of the same size as A
        2 - For each column find the pivot element (largest magnitude element)
        3 - Swap the pivot row with the current row if the pivot row is not the current row
        4 - Divide the pivot row by the pivot element to make it (1)
        5 - Make all other numbers in this column (0) by subtracting it from the pivot row
        multiplied by another number in the pivot column
        */

bool inverseMatrix(const Matrix& a, Matrix& out) {
    //Checking that A is square matrix 
    if (!a.canInverse()) {
        return false;
    }

	int n = a.getRows();  // As A is square matrix ,so rows = cols


	// Step 1: Let left = A and right = I   -->  [A | I]
    Matrix left(n, n);
    Matrix right(n, n);

    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            left.setElement(r, c, a.getElement(r, c));
            if (r == c) {
                right.setElement(r, c, Complex(1.0f, 0.0f));
            }
            else {
                right.setElement(r, c, Complex(0.0f, 0.0f));
            }
        }
    }


    // Gauss-Jordan elimination

    for (int col = 0; col < n; col++) {
		// Step 2: Find the pivot element (largest magnitude element) in the each column
        int pivotRow = col;
        float maxMag = left.getElement(col, col).magnitude();

        for (int r = col + 1; r < n; r++) {
            float currentMag = left.getElement(r, col).magnitude();
            if (currentMag > maxMag) {
                maxMag = currentMag;
                pivotRow = r;
            }
        }

            //If the largest pivot element is (0), the matrix has no inverse
        if (left.getElement(pivotRow, col).isZero()) {
            return false;
        }

		// Step 3: Swap the pivot row with the current row if the pivot row is not the current row
        if (pivotRow != col) {
            for (int c = 0; c < n; c++) {
                Complex tempLeft = left.getElement(col, c);
                left.setElement(col, c, left.getElement(pivotRow, c));
                left.setElement(pivotRow, c, tempLeft);

                Complex tempRight = right.getElement(col, c);
                right.setElement(col, c, right.getElement(pivotRow, c));
                right.setElement(pivotRow, c, tempRight);
            }
        }

        // Step 4: Divide the pivot row by the pivot element to make it (1)
        Complex pivot = left.getElement(col, col);
        for (int c = 0; c < n; c++) {
            left.setElement(col, c, left.getElement(col, c).div(pivot));
            right.setElement(col, c, right.getElement(col, c).div(pivot));
        }

        // Step 5: Eliminate all other numbers in this column make them (0)
        for (int r = 0; r < n; r++) {
            if (r != col) {
                Complex factor = left.getElement(r, col);
                for (int c = 0; c < n; c++) {
                    Complex newLeft = left.getElement(r, c).sub(factor.mul(left.getElement(col, c)));
                    left.setElement(r, c, newLeft);

                    Complex newRight = right.getElement(r, c).sub(factor.mul(right.getElement(col, c)));
                    right.setElement(r, c, newRight);
                }
            }
        }
    }

    //Copy result into out

    out.setSize(n, n);
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            out.setElement(r, c, right.getElement(r, c));
        }
    }

    return true;
}


// Dividing Matrices 

//  A / B = A * inverse(B) 

 bool divideMatrix(const Matrix& a, const Matrix& b, Matrix& result) {
    if (!a.canDivide(b)) {
        return false;
    }

    Matrix invB;
    if (!inverseMatrix(b, invB)) {
        return false;
    }

    return multiplyMatrices(a, invB, result);

 }





