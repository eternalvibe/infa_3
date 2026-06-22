#ifndef POLYNOMIAL_H
#define POLYNOMIAL_H

#include "MutableArraySequence.h"
#include <cmath>
#include <stdexcept>
#include <algorithm>

template<typename T>
class Polynomial {
private:
    MutableArraySequence<T>* coeffs;

    // Удаление старших нулевых коэффициентов
    void trim() {
        while (coeffs->GetLength() > 0 && coeffs->GetLast() == T())
            coeffs->RemoveLast();
    }

public:
    // ---------- Конструкторы ----------
    Polynomial() : coeffs(new MutableArraySequence<T>()) {}

    Polynomial(std::initializer_list<T> list) : coeffs(new MutableArraySequence<T>()) {
        for (const auto& c : list)
            coeffs->Append(c);
        trim();
    }

    Polynomial(const T* arr, int count) : coeffs(new MutableArraySequence<T>(arr, count)) {
        trim();
    }

    Polynomial(const Polynomial& other) : coeffs(new MutableArraySequence<T>(*other.coeffs)) {}

    Polynomial(Polynomial&& other) noexcept : coeffs(other.coeffs) {
        other.coeffs = new MutableArraySequence<T>();
    }

    ~Polynomial() {
        delete coeffs;
    }

    Polynomial& operator=(const Polynomial& other) {
        if (this != &other) {
            delete coeffs;
            coeffs = new MutableArraySequence<T>(*other.coeffs);
        }
        return *this;
    }

    Polynomial& operator=(Polynomial&& other) noexcept {
        if (this != &other) {
            delete coeffs;
            coeffs = other.coeffs;
            other.coeffs = new MutableArraySequence<T>();
        }
        return *this;
    }


    // ---------- Доступ к коэффициентам ----------
    int Degree() const {
        return coeffs->GetLength() - 1;
    }

    // Коэффициент при x^deg (0 если степень отсутствует)
    T GetCoeff(int deg) const {
        if (deg < 0)
            throw std::out_of_range("Negative degree");
        if (deg >= coeffs->GetLength())
            return T();
        return coeffs->Get(deg);
    }

    void SetCoeff(int deg, const T& value) {
        if (deg < 0)
            throw std::out_of_range("Negative degree");
        // Расширяем последовательность нулями, если необходимо
        while (coeffs->GetLength() <= deg)
            coeffs->Append(T());
        (*coeffs)[deg] = value;
        trim();
    }

    // ---------- Арифметические операции (модифицирующие) ----------
    Polynomial& Add(const Polynomial& other) {
        int maxDeg = std::max(coeffs->GetLength(), other.coeffs->GetLength());
        while (coeffs->GetLength() < maxDeg)
            coeffs->Append(T());
        for (int i = 0; i < other.coeffs->GetLength(); ++i)
            (*coeffs)[i] = (*coeffs)[i] + other.coeffs->Get(i);
        trim();
        return *this;
    }

    Polynomial& MultiplyScalar(const T& scalar) {
        for (int i = 0; i < coeffs->GetLength(); ++i)
            (*coeffs)[i] = (*coeffs)[i] * scalar;
        trim();
        return *this;
    }

    // ---------- Умножение двух многочленов ----------
    Polynomial Multiply(const Polynomial& other) const {
        int n = coeffs->GetLength();
        int m = other.coeffs->GetLength();
        if (n == 0 || m == 0)
            return Polynomial();   // нулевой многочлен
        Polynomial res;
        for (int i = 0; i < n + m - 1; ++i)
            res.SetCoeff(i, T());
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                T prod = coeffs->Get(i) * other.coeffs->Get(j);
                T cur = res.GetCoeff(i + j);
                res.SetCoeff(i + j, cur + prod);
            }
        }
        res.trim();
        return res;
    }

    // ---------- Композиция многочленов: this(inner(x)) ----------
    Polynomial Compose(const Polynomial& inner) const {
        // P(Q) = a0 + a1*Q + a2*Q^2 + ... + an*Q^n
        Polynomial result;   // 0
        Polynomial power;    // текущая степень Q^k, начинаем с Q^0 = 1
        power.SetCoeff(0, T(1));
        for (int i = 0; i < coeffs->GetLength(); ++i) {
            T a_i = coeffs->Get(i);
            if (a_i != T()) {
                Polynomial term = power;
                term.MultiplyScalar(a_i);
                result.Add(term);
            }
            power = power.Multiply(inner);
        }
        return result;
    }

    // ---------- Вычисление значения в точке x ----------
    T Evaluate(const T& x) const {
        T result = T();
        // Схема Горнера: a0 + x*(a1 + x*(a2 + ...))
        for (int i = coeffs->GetLength() - 1; i >= 0; --i)
            result = result * x + coeffs->Get(i);
        return result;
    }

    // ---------- Норма (сумма модулей коэффициентов) ----------
    double Norm() const {
        double sum = 0.0;
        for (int i = 0; i < coeffs->GetLength(); ++i)
            sum += abs(coeffs->Get(i));
        return sum;
    }

    // ---------- Операторы (возвращают новые объекты) ----------
    Polynomial operator+(const Polynomial& other) const {
        Polynomial res = *this;
        res.Add(other);
        return res;
    }

    Polynomial operator*(const Polynomial& other) const {
        return Multiply(other);
    }

    Polynomial operator*(const T& scalar) const {
        Polynomial res = *this;
        res.MultiplyScalar(scalar);
        return res;
    }
};

#endif // POLYNOMIAL_H