
//matrix header
#pragma once
#include "Complex.h"

const int MAX_SIZE = 100;

class Matrix {
private:
    int rows;
    int cols;
    Complex data[MAX_SIZE][MAX_SIZE];

public:
    // Constructors
    Matrix();
    Matrix(int r, int c);

    // Getters (Accessors)
    int getRows() const;
    int getCols() const;
    Complex getElement(int r, int c) const;

    // Setters (Mutators)
    bool setSize(int r, int c);
    bool setElement(int r, int c, const Complex& value);

    // Size Check Functions
    bool isValidSize(int r, int c) const;
    bool isSquare() const;
    bool canAdd(const Matrix& other) const;
    bool canSubtract(const Matrix& other) const;
    bool canMultiply(const Matrix& other) const;
    bool canPower() const;
    bool canDeterminant() const;
    bool canInverse() const;
    bool canDivide(const Matrix& other) const;
};
//matrix main code

Matrix::Matrix() : rows(0), cols(0) {}

Matrix::Matrix(int r, int c) : rows(0), cols(0) {
    setSize(r, c);
}

int Matrix::getRows() const {
    return rows;
}

int Matrix::getCols() const {
    return cols;
}

Complex Matrix::getElement(int r, int c) const {
    if (r >= 0 && r < rows && c >= 0 && c < cols) {
        return data[r][c];
    }
    return Complex(0.0f, 0.0f);
}

bool Matrix::isValidSize(int r, int c) const {
    return (r >= 1 && r <= MAX_SIZE && c >= 1 && c <= MAX_SIZE);
}

bool Matrix::setSize(int r, int c) {
    if (isValidSize(r, c)) {
        rows = r;
        cols = c;
        return true;
    }
    return false;
}

bool Matrix::setElement(int r, int c, const Complex& value) {
    if (r >= 0 && r < rows && c >= 0 && c < cols) {
        data[r][c] = value;
        return true;
    }
    return false;
}

bool Matrix::isSquare() const {
    return (rows > 0 && rows == cols);
}

bool Matrix::canAdd(const Matrix& other) const {
    return (rows > 0 && cols > 0 && rows == other.rows && cols == other.cols);
}

bool Matrix::canSubtract(const Matrix& other) const {
    return canAdd(other);
}

bool Matrix::canMultiply(const Matrix& other) const {
    return (rows > 0 && cols > 0 && other.rows > 0 && other.cols > 0 && cols == other.rows);
}

bool Matrix::canPower() const {
    return isSquare();
}

bool Matrix::canDeterminant() const {
    return isSquare();
}

bool Matrix::canInverse() const {
    return isSquare();
}

bool Matrix::canDivide(const Matrix& other) const {
    return (other.isSquare() && canMultiply(other));
}

