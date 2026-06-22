#ifndef SQUAREMATRIX_H
#define SQUAREMATRIX_H

#include <iostream>
#include <initializer_list>

template<typename Elem>
class SquareMatrix {
private:
    static const int N = 2;
    Elem data[N][N];
public:
    SquareMatrix() {
        for (int i = 0; i < N; ++i)
            for (int j = 0; j < N; ++j)
                data[i][j] = Elem(0);
    }
    SquareMatrix(int val) {
        for (int i = 0; i < N; ++i)
            for (int j = 0; j < N; ++j)
                data[i][j] = (i == j) ? val : 0;
    }
    SquareMatrix(std::initializer_list<Elem> list) {
        auto it = list.begin();
        for (int i = 0; i < N; ++i)
            for (int j = 0; j < N; ++j)
                data[i][j] = (it != list.end()) ? *it++ : Elem(0);
    }
    SquareMatrix(const SquareMatrix& other) {
        for (int i = 0; i < N; ++i)
            for (int j = 0; j < N; ++j)
                data[i][j] = other.data[i][j];
    }

    SquareMatrix& operator=(const SquareMatrix& other) {
        if (this != &other) {
            for (int i = 0; i < N; ++i)
                for (int j = 0; j < N; ++j)
                    data[i][j] = other.data[i][j];
        }
        return *this;
    }

    SquareMatrix operator+(const SquareMatrix& other) const {
        SquareMatrix res;
        for (int i = 0; i < N; ++i)
            for (int j = 0; j < N; ++j)
                res.data[i][j] = data[i][j] + other.data[i][j];
        return res;
    }

    SquareMatrix operator*(const SquareMatrix& other) const {
        SquareMatrix res;
        for (int i = 0; i < N; ++i)
            for (int j = 0; j < N; ++j)
                for (int k = 0; k < N; ++k)
                    res.data[i][j] = res.data[i][j] + data[i][k] * other.data[k][j];
        return res;
    }

    SquareMatrix operator*(Elem scalar) const {
        SquareMatrix res;
        for (int i = 0; i < N; ++i)
            for (int j = 0; j < N; ++j)
                res.data[i][j] = data[i][j] * scalar;
        return res;
    }

    bool operator==(const SquareMatrix& other) const {
        for (int i = 0; i < N; ++i)
            for (int j = 0; j < N; ++j)
                if (data[i][j] != other.data[i][j]) return false;
        return true;
    }
    bool operator!=(const SquareMatrix& other) const { return !(*this == other); }

};

#endif