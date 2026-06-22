#ifndef COMPLEX_H
#define COMPLEX_H

#include <iostream>
#include <cmath>

class Complex {
    double re, im;
public:
    Complex(double r = 0, double i = 0) : re(r), im(i) {}
    double real() const { return re; }
    double imag() const { return im; }
    // Сложение
    Complex operator+(const Complex& other) const {
        return Complex(re + other.re, im + other.im);
    }
    // Вычитание
    Complex operator-(const Complex& other) const {
        return Complex(re - other.re, im - other.im);
    }
    // Умножение двух комплексных чисел
    Complex operator*(const Complex& other) const {
        return Complex(
            re * other.re - im * other.im,
            re * other.im + im * other.re
        );
    }
    // Умножение на скаляр (double)
    Complex operator*(double scalar) const {
        return Complex(re * scalar, im * scalar);
    }
    // Сравнение
    bool operator==(const Complex& other) const {
        return re == other.re && im == other.im;
    }
    bool operator!=(const Complex& other) const {
        return !(*this == other);
    }
    // Оператор вывода
    friend std::ostream& operator<<(std::ostream& os, const Complex& c) {
        os << c.re;
        if (c.im >= 0) os << '+';
        os << c.im << 'i';
        return os;
    }
    // Оператор ввода (формат: real imag)
    friend std::istream& operator>>(std::istream& is, Complex& c) {
        is >> c.re >> c.im;
        return is;
    }
};
inline double abs(const Complex& c) {
    return std::sqrt(c.real() * c.real() + c.imag() * c.imag());
}
#endif