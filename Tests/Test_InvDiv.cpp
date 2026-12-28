// Testing Inverse and Divide Operations for Matrices

#include <iostream>
#include "Matrix.h"
#include "InvDiv.h"
using namespace std;

int main() {
    // Inverse Test
    
	// A = [1 -2.5; 4 5.2]
    Matrix A(2, 2);
    A.setElement(0, 0, Complex(1.0f, 0.0f));
    A.setElement(0, 1, Complex(-2.5f, 0.0f));
    A.setElement(1, 0, Complex(4.0f, 0.0f));
    A.setElement(1, 1, Complex(5.2f, 0.0f));

	// Expected inverse: [0.3421 0.1645;-0.2632 0.0658]
    Matrix expectedInv(2, 2);
    expectedInv.setElement(0, 0, Complex(0.342105f, 0.0f));
    expectedInv.setElement(0, 1, Complex(0.164474f, 0.0f));
    expectedInv.setElement(1, 0, Complex(-0.263158f, 0.0f));
    expectedInv.setElement(1, 1, Complex(0.065789f, 0.0f));

    Matrix actualInv;
    bool Inv = inverseMatrix(A, actualInv);

    cout << "Expected inverse: [0.3421 0.1645;-0.2632 0.0658]" << endl;
    cout << "Actual inverse: ";

    if (Inv) {
        cout << "[";
        for (int r = 0; r < actualInv.getRows(); r++) {
            if (r > 0) cout << ";";
            for (int c = 0; c < actualInv.getCols(); c++) {
                if (c > 0) cout << " ";
                cout << actualInv.getElement(r, c).getReal() + 0.0f;
            }
        }
        cout << "]" << endl;
    }
    else {
        cout << "ERROR" << endl;
    }

    bool InvEqual = Inv;
    for (int r = 0; r < 2 && InvEqual; r++) {
        for (int c = 0; c < 2 && InvEqual; c++) {
            if (!actualInv.getElement(r, c).isEqual(expectedInv.getElement(r, c))) {
                InvEqual = false;
            }
        }
    }
    if (InvEqual) cout << "PASS" << endl;
    else cout << "FAIL" << endl;

    cout << endl;


	// Divide Test

	// B = [4 2; 6 8]
    Matrix B(2, 2);
    B.setElement(0, 0, Complex(4.0f, 0.0f));
    B.setElement(0, 1, Complex(2.0f, 0.0f));
    B.setElement(1, 0, Complex(6.0f, 0.0f));
    B.setElement(1, 1, Complex(8.0f, 0.0f));
	// C = [2 0; 2 0]
    Matrix C(2, 2);
    C.setElement(0, 0, Complex(2.0f, 0.0f));
    C.setElement(0, 1, Complex(0.0f, 0.0f));
    C.setElement(1, 0, Complex(0.0f, 0.0f));
    C.setElement(1, 1, Complex(2.0f, 0.0f));
	// Expected divide: [2 1;3 4]
    Matrix expectedDiv(2, 2);
    expectedDiv.setElement(0, 0, Complex(2.0f, 0.0f));
    expectedDiv.setElement(0, 1, Complex(1.0f, 0.0f));
    expectedDiv.setElement(1, 0, Complex(3.0f, 0.0f));
    expectedDiv.setElement(1, 1, Complex(4.0f, 0.0f));

    Matrix actualDiv;
    bool Div = divideMatrix(B, C, actualDiv);

    cout << "Expected divide : [2 1;3 4]" << endl;
    cout << "Actual divide :   ";
    if (Div) {
        cout << "[";
        for (int r = 0; r < actualDiv.getRows(); r++) {
            if (r > 0) cout << ";";
            for (int c = 0; c < actualDiv.getCols(); c++) {
                if (c > 0) cout << " ";
                cout << actualDiv.getElement(r, c).getReal() + 0.0f;
            }
        }
        cout << "]" << endl;
    }
    else {
        cout << "ERROR" << endl;
    }

    bool DivEqual = Div;
    for (int r = 0; r < 2 && DivEqual; r++) {
        for (int c = 0; c < 2 && DivEqual; c++) {
            if (!actualDiv.getElement(r, c).isEqual(expectedDiv.getElement(r, c))) {
                DivEqual = false;
            }
        }
    }
    if (DivEqual) cout << "PASS" << endl;
    else cout << "FAIL" << endl;

    return 0;
}