#include "Polynomial.h"
#include "Complex.h"
#include "SquareMatrix.h"
#include "test_utils.h"
#include <cassert>
#include <iostream>

// ----------------------------------------------------------------------
// Вспомогательная функция сравнения многочленов
// ----------------------------------------------------------------------
template<typename T>
bool polynomialsEqual(const Polynomial<T>& p, const Polynomial<T>& q, int maxDeg = 10) {
    for (int i = 0; i <= maxDeg; ++i) {
        if (p.GetCoeff(i) != q.GetCoeff(i)) return false;
    }
    return true;
}

// ----------------------------------------------------------------------
// 1. Базовые операции
// ----------------------------------------------------------------------
void test_poly_basic() {
    Polynomial<int> p;
    assert(p.Degree() == -1);
    assert(p.GetCoeff(0) == 0);

    p.SetCoeff(0, 5);
    p.SetCoeff(2, 3);
    assert(p.GetCoeff(0) == 5);
    assert(p.GetCoeff(2) == 3);
    assert(p.GetCoeff(1) == 0);
    assert(p.Degree() == 2);

    p.SetCoeff(2, 0);
    assert(p.Degree() == 0);
    assert(p.GetCoeff(0) == 5);

    Polynomial<int> p2({ 1,2,3 });
    assert(p2.GetCoeff(0) == 1);
    assert(p2.GetCoeff(2) == 3);
    assert(p2.Degree() == 2);

    std::cout << "[OK] test_poly_basic\n";
}

// ----------------------------------------------------------------------
// 2. Исключения
// ----------------------------------------------------------------------
void test_poly_exceptions() {
    Polynomial<int> p;
    ASSERT_THROW(p.GetCoeff(-1), std::out_of_range);
    ASSERT_THROW(p.SetCoeff(-5, 10), std::out_of_range);
    // нормальные вызовы
    p.SetCoeff(5, 100);
    assert(p.GetCoeff(5) == 100);
    std::cout << "[OK] test_poly_exceptions\n";
}

// ----------------------------------------------------------------------
// 3. Копирование и перемещение
// ----------------------------------------------------------------------
void test_poly_copy_move() {
    Polynomial<int> p1({ 1,2,3 });
    Polynomial<int> p2(p1);
    assert(polynomialsEqual(p1, p2));
    p2.SetCoeff(1, 100);
    assert(p1.GetCoeff(1) == 2);
    assert(p2.GetCoeff(1) == 100);

    Polynomial<int> p3(std::move(p2));
    assert(p3.GetCoeff(0) == 1);
    assert(p3.GetCoeff(1) == 100);
    assert(p3.GetCoeff(2) == 3);
    assert(p2.Degree() == -1);

    Polynomial<int> p4;
    p4 = p1;
    assert(polynomialsEqual(p1, p4));
    p4.SetCoeff(0, 999);
    assert(p1.GetCoeff(0) == 1);

    Polynomial<int> p5;
    p5 = std::move(p4);
    assert(p5.GetCoeff(0) == 999);
    assert(p4.Degree() == -1);

    p1 = p1;
    assert(p1.GetCoeff(0) == 1);
    p1 = std::move(p1);
    assert(p1.GetCoeff(0) == 1);

    std::cout << "[OK] test_poly_copy_move\n";
}

// ----------------------------------------------------------------------
// 4. Сложение
// ----------------------------------------------------------------------
void test_poly_addition() {
    Polynomial<int> p1({ 1,2,3 });
    Polynomial<int> p2({ 0,1 });
    auto sum = p1 + p2;
    assert(sum.GetCoeff(0) == 1);
    assert(sum.GetCoeff(1) == 3);
    assert(sum.GetCoeff(2) == 3);
    assert(sum.Degree() == 2);

    Polynomial<int> empty;
    auto s1 = p1 + empty;
    assert(polynomialsEqual(p1, s1));
    auto s2 = empty + p1;
    assert(polynomialsEqual(p1, s2));

    Polynomial<int> a({ 1,2,3 });
    Polynomial<int> b({ -1,-2,-3 });
    auto zero = a + b;
    assert(zero.Degree() == -1);
    assert(zero.GetCoeff(0) == 0);

    std::cout << "[OK] test_poly_addition\n";
}

// ----------------------------------------------------------------------
// 5. Умножение на скаляр
// ----------------------------------------------------------------------
void test_poly_scalar_mul() {
    Polynomial<int> p({ 1,2,3 });
    auto scaled = p * 2;
    assert(scaled.GetCoeff(0) == 2);
    assert(scaled.GetCoeff(1) == 4);
    assert(scaled.GetCoeff(2) == 6);
    assert(scaled.Degree() == 2);

    auto zero = p * 0;
    assert(zero.Degree() == -1);
    assert(zero.GetCoeff(0) == 0);

    Polynomial<int> empty;
    auto emptyScaled = empty * 5;
    assert(emptyScaled.Degree() == -1);

    std::cout << "[OK] test_poly_scalar_mul\n";
}

// ----------------------------------------------------------------------
// 6. Умножение многочленов
// ----------------------------------------------------------------------
void test_poly_multiplication() {
    Polynomial<int> p1({ 1,2,3 });
    Polynomial<int> p2({ 0,1 });
    auto prod = p1 * p2;
    assert(prod.GetCoeff(0) == 0);
    assert(prod.GetCoeff(1) == 1);
    assert(prod.GetCoeff(2) == 2);
    assert(prod.GetCoeff(3) == 3);
    assert(prod.Degree() == 3);

    Polynomial<int> constPoly({ 5 });
    auto prodConst = p1 * constPoly;
    assert(prodConst.GetCoeff(0) == 5);
    assert(prodConst.GetCoeff(1) == 10);
    assert(prodConst.GetCoeff(2) == 15);

    auto square = p1 * p1;
    assert(square.GetCoeff(0) == 1);
    assert(square.GetCoeff(1) == 4);
    assert(square.GetCoeff(2) == 10);
    assert(square.GetCoeff(3) == 12);
    assert(square.GetCoeff(4) == 9);

    Polynomial<int> empty;
    auto prodEmpty = p1 * empty;
    assert(prodEmpty.Degree() == -1);

    std::cout << "[OK] test_poly_multiplication\n";
}

// ----------------------------------------------------------------------
// 7. Вычисление значения (Evaluate)
// ----------------------------------------------------------------------
void test_poly_evaluation() {
    Polynomial<int> p({ 1,2,3 });
    assert(p.Evaluate(0) == 1);
    assert(p.Evaluate(1) == 6);
    assert(p.Evaluate(2) == 17);
    assert(p.Evaluate(-1) == 2);

    Polynomial<int> constPoly({ 5 });
    assert(constPoly.Evaluate(100) == 5);

    Polynomial<int> zero;
    assert(zero.Evaluate(10) == 0);

    std::cout << "[OK] test_poly_evaluation\n";
}

// ----------------------------------------------------------------------
// 8. Норма (Norm)
// ----------------------------------------------------------------------
void test_poly_norm() {
    Polynomial<int> p({ 1,-2,3 });
    assert(p.Norm() == 6.0);
    Polynomial<int> p2({ 0,0,0 });
    assert(p2.Norm() == 0.0);
    Polynomial<int> empty;
    assert(empty.Norm() == 0.0);
    std::cout << "[OK] test_poly_norm\n";
}

// ----------------------------------------------------------------------
// 9. Композиция
// ----------------------------------------------------------------------
void test_poly_composition() {
    Polynomial<int> P({ 1,2,3 });
    Polynomial<int> Q({ 1,1 });
    auto composed = P.Compose(Q);
    assert(composed.GetCoeff(0) == 6);
    assert(composed.GetCoeff(1) == 8);
    assert(composed.GetCoeff(2) == 3);
    assert(composed.Degree() == 2);

    Polynomial<int> C({ 5 });
    auto compConst = P.Compose(C);
    assert(compConst.Degree() == 0);
    assert(compConst.GetCoeff(0) == P.Evaluate(5));

    Polynomial<int> zero;
    auto compZero = P.Compose(zero);
    assert(compZero.Degree() == 0);
    assert(compZero.GetCoeff(0) == P.GetCoeff(0));

    auto compEmpty = zero.Compose(P);
    assert(compEmpty.Degree() == -1);

    std::cout << "[OK] test_poly_composition\n";
}

// ----------------------------------------------------------------------
// 10. Тесты с типом Complex
// ----------------------------------------------------------------------
void test_poly_with_complex() {
    Complex i(0, 1), one(1, 0);
    Polynomial<Complex> p({ one, i });
    auto val = p.Evaluate(one);
    assert(val.real() == 1 && val.imag() == 1);

    auto p2 = p * p;
    assert(p2.GetCoeff(0).real() == 1);
    assert(p2.GetCoeff(1).imag() == 2);
    assert(p2.GetCoeff(2).real() == -1);

    auto composed = p.Compose(p);
    assert(composed.GetCoeff(0).real() == 1 && composed.GetCoeff(0).imag() == 1);
    assert(composed.GetCoeff(1).real() == -1 && composed.GetCoeff(1).imag() == 0);

    std::cout << "[OK] test_poly_with_complex\n";
}

// ----------------------------------------------------------------------
// 11. Тесты с типом SquareMatrix<int>
// ----------------------------------------------------------------------
void test_poly_with_square_matrix() {
    using Mat = SquareMatrix<int>;
    Mat E({ 1,0,0,1 });
    Mat A({ 2,0,0,2 });
    Mat B({ 0,1,1,0 });

    Polynomial<Mat> p({ E, A });
    auto val = p.Evaluate(B);
    Mat expected = E + (A * B);
    assert(val == expected);

    Polynomial<Mat> q({ B });
    auto prod = p * q;
    assert(prod.GetCoeff(1) == B);
    assert(prod.GetCoeff(2) == (A * B));

    auto composed = p.Compose(q);
    assert(composed.GetCoeff(0) == E);
    assert(composed.GetCoeff(1) == (A * B));

    std::cout << "[OK] test_poly_with_square_matrix\n";
}

// ----------------------------------------------------------------------
// Запуск всех тестов многочлена
// ----------------------------------------------------------------------
void run_polynomial_tests() {
    std::cout << "\n========== Polynomial Tests ==========\n";
    test_poly_basic();
    test_poly_exceptions();
    test_poly_copy_move();
    test_poly_addition();
    test_poly_scalar_mul();
    test_poly_multiplication();
    test_poly_evaluation();
    test_poly_norm();
    test_poly_composition();
    test_poly_with_complex();
    std::cout << "========== Polynomial Tests Finished ==========\n";
}