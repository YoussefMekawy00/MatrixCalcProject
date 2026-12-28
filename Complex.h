#pragma once
// complex header
class Complex {
private:
    float real;
    float imag;

public:
    // Constructors
    Complex();
    Complex(float r);
    Complex(float r, float i);

    // Getters (Accessors)
    float getReal() const;
    float getImag() const;

    // Setters (Mutators)
    void setReal(float r);
    void setImag(float i);

    // Helper / Predicate functions
    bool isZero() const;
    bool isEqual(const Complex& other) const;
    float magnitude() const;

    // Arithmetic member functions
    Complex add(const Complex& other) const;
    Complex sub(const Complex& other) const;
    Complex mul(const Complex& other) const;
    Complex div(const Complex& other) const;
};
//complex main code
#include "Complex.h"
#include <cmath>

using namespace std;

Complex::Complex() : real(0.0f), imag(0.0f) {}

Complex::Complex(float r) : real(r), imag(0.0f) {}

Complex::Complex(float r, float i) : real(r), imag(i) {}

float Complex::getReal() const {
    return real;
}

float Complex::getImag() const {
    return imag;
}

void Complex::setReal(float r) {
    real = r;
}

void Complex::setImag(float i) {
    imag = i;
}

bool Complex::isZero() const {
    return (fabs(real) < 1e-6f && fabs(imag) < 1e-6f);
}

bool Complex::isEqual(const Complex& other) const {
    return (fabs(real - other.real) < 1e-5f && fabs(imag - other.imag) < 1e-5f);
}

float Complex::magnitude() const {
    return sqrt(real * real + imag * imag);
}

Complex Complex::add(const Complex& other) const {
    Complex result(real + other.real, imag + other.imag);
    return result;
}

Complex Complex::sub(const Complex& other) const {
    Complex result(real - other.real, imag - other.imag);
    return result;
}

Complex Complex::mul(const Complex& other) const {
    float r = (real * other.real) - (imag * other.imag);
    float i = (real * other.imag) + (imag * other.real);
    return Complex(r, i);
}

Complex Complex::div(const Complex& other) const {
    float denom = (other.real * other.real) + (other.imag * other.imag);
    if (denom < 1e-12f) {
        return Complex(0.0f, 0.0f);
    }
    float r = ((real * other.real) + (imag * other.imag)) / denom;
    float i = ((imag * other.real) - (real * other.imag)) / denom;
    return Complex(r, i);
}
