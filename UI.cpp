// ui.cpp
#include "Stack.h"
#include "Queue.h"
#include "Polynomial.h"
#include "Complex.h"
#include <iostream>
#include <string>
#include <limits>
#include <type_traits>

// ----- Вспомогательные функции для ввода -----
template<typename T>
T readValue(const std::string& prompt) {
    std::cout << prompt;
    T val;
    std::cin >> val;
    return val;
}

template<>
Complex readValue<Complex>(const std::string& prompt) {
    std::cout << prompt << " (real imag): ";
    double r, i;
    std::cin >> r >> i;
    return Complex(r, i);
}

template<>
std::string readValue<std::string>(const std::string& prompt) {
    std::cout << prompt;
    std::string val;
    std::cin >> val;
    return val;
}

// ----- Печать -----
template<typename T>
void printStack(const Stack<T>& s) {
    std::cout << "Stack [";
    for (size_t i = 0; i < s.Size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << s[i];
    }
    std::cout << "] (size=" << s.Size() << ")\n";
}

template<typename T>
void printQueue(const Queue<T>& q) {
    std::cout << "Queue [";
    for (size_t i = 0; i < q.Size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << q[i];
    }
    std::cout << "] (size=" << q.Size() << ")\n";
}

template<typename T>
void printPolynomial(const Polynomial<T>& p) {
    std::cout << "Polynomial: ";
    bool first = true;
    for (int i = 0; i <= p.Degree(); ++i) {
        T coeff = p.GetCoeff(i);
        if (coeff == T(0)) continue;
        if (!first) std::cout << " + ";
        first = false;
        std::cout << coeff;
        if (i == 1) std::cout << "x";
        else if (i > 1) std::cout << "x^" << i;
    }
    if (first) std::cout << "0";
    std::cout << std::endl;
}

// ----- Операции map/where/reduce/split с проверкой типа -----
template<typename T>
void stackMap(const Stack<T>& s) {
    if constexpr (std::is_arithmetic_v<T> || std::is_same_v<T, Complex>) {
        auto* mapped = s.Map([](T x) { return x * 2; });
        std::cout << "Mapped (x2): ";
        printStack(*mapped);
        delete mapped;
    }
    else {
        std::cout << "Map not supported for this type.\n";
    }
}

template<typename T>
void stackWhere(const Stack<T>& s) {
    if constexpr (std::is_arithmetic_v<T>) {
        auto* filtered = s.Where([](T x) { return x > T(0); });
        std::cout << "Positive numbers: ";
        printStack(*filtered);
        delete filtered;
    }
    else {
        std::cout << "Where not supported for non-arithmetic types.\n";
    }
}

template<typename T>
void stackReduce(const Stack<T>& s) {
    if constexpr (std::is_arithmetic_v<T> || std::is_same_v<T, Complex>) {
        T sum = s.Reduce([](T a, T b) { return a + b; }, T(0));
        std::cout << "Sum: " << sum << std::endl;
    }
    else {
        std::cout << "Reduce not supported for this type.\n";
    }
}

template<typename T>
void queueMap(const Queue<T>& q) {
    if constexpr (std::is_arithmetic_v<T> || std::is_same_v<T, Complex>) {
        auto* mapped = q.Map([](T x) { return x * 2; });
        std::cout << "Mapped (x2): ";
        printQueue(*mapped);
        delete mapped;
    }
    else {
        std::cout << "Map not supported for this type.\n";
    }
}

template<typename T>
void queueWhere(const Queue<T>& q) {
    if constexpr (std::is_arithmetic_v<T>) {
        auto* filtered = q.Where([](T x) { return x > T(0); });
        std::cout << "Positive numbers: ";
        printQueue(*filtered);
        delete filtered;
    }
    else {
        std::cout << "Where not supported for non-arithmetic types.\n";
    }
}

template<typename T>
void queueReduce(const Queue<T>& q) {
    if constexpr (std::is_arithmetic_v<T> || std::is_same_v<T, Complex>) {
        T sum = q.Reduce([](T a, T b) { return a + b; }, T(0));
        std::cout << "Sum: " << sum << std::endl;
    }
    else {
        std::cout << "Reduce not supported for this type.\n";
    }
}

template<typename T>
void queueSplit(Queue<T>& q) {
    if constexpr (std::is_arithmetic_v<T>) {
        auto [pos, neg] = q.Split([](T x) { return x > T(0); });
        std::cout << "Positive: ";
        printQueue(*pos);
        std::cout << "Non-positive: ";
        printQueue(*neg);
        delete pos; delete neg;
    }
    else {
        std::cout << "Split not supported for this type (requires numeric type).\n";
    }
}

// ----- Вспомогательная функция для ввода последовательности с завершением -----
template<typename T>
bool readSequence(Stack<T>& target, const std::string& message) {
    std::cout << message << " (end with non-number):\n";
    while (true) {
        T val;
        if (std::cin >> val) target.Push(val);
        else break;
    }
    if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return true;
    }
    return false;
}

template<typename T>
bool readSequence(Queue<T>& target, const std::string& message) {
    std::cout << message << " (end with non-number):\n";
    while (true) {
        T val;
        if (std::cin >> val) target.Enqueue(val);
        else break;
    }
    if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return true;
    }
    return false;
}

// ----- Интерактивные режимы -----
template<typename T>
void stackInteractive() {
    Stack<T> s;
    std::string cmd;
    std::cout << "\n--- Stack commands ---\n";
    std::cout << "push, pop, top, size, clear, print, concat, sub start end, find, map, where, reduce, exit\n";
    while (true) {
        std::cout << "stack> ";
        std::cin >> cmd;
        if (cmd == "push") {
            T val = readValue<T>("  value: ");
            s.Push(val);
            printStack(s);
        }
        else if (cmd == "pop") {
            try {
                T val = s.Pop();
                std::cout << "Popped: " << val << std::endl;
                printStack(s);
            }
            catch (const std::exception& e) {
                std::cout << "Error: " << e.what() << std::endl;
            }
        }
        else if (cmd == "top") {
            try { std::cout << "Top: " << s.Top() << std::endl; }
            catch (const std::exception& e) { std::cout << "Error: " << e.what() << std::endl; }
        }
        else if (cmd == "size") { std::cout << "Size: " << s.Size() << std::endl; }
        else if (cmd == "clear") { s.Clear(); std::cout << "Cleared.\n"; }
        else if (cmd == "print") { printStack(s); }
        else if (cmd == "concat") {
            if constexpr (std::is_same_v<T, Complex>) {
                std::cout << "Concat not supported for Complex.\n";
            }
            else {
                Stack<T> s2;
                if (readSequence(s2, "Enter elements for second stack")) {
                    auto* res = s.Concat(s2);
                    std::cout << "Concatenated: ";
                    printStack(*res);
                    delete res;
                }
                else {
                    std::cout << "Failed to read second stack.\n";
                }
            }
        }
        else if (cmd == "sub") {
            int start, end;
            std::cout << "  start: "; std::cin >> start;
            std::cout << "  end: ";   std::cin >> end;
            if (std::cin.fail()) {
                std::cout << "Invalid indices. Please enter integers.\n";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                continue;
            }
            try {
                auto* sub = s.Subsequence(start, end);
                std::cout << "Subsequence: ";
                printStack(*sub);
                delete sub;
            }
            catch (const std::exception& e) {
                std::cout << "Error: " << e.what() << std::endl;
            }
        }
        else if (cmd == "find") {
            if constexpr (std::is_same_v<T, Complex>) {
                std::cout << "Find not supported for Complex.\n";
            }
            else {
                Stack<T> pat;
                if (readSequence(pat, "Enter pattern elements")) {
                    int idx = s.IndexOfSubsequence(pat);
                    if (idx >= 0) std::cout << "Found at index " << idx << std::endl;
                    else std::cout << "Not found.\n";
                }
            }
        }
        else if (cmd == "map") { stackMap(s); }
        else if (cmd == "where") { stackWhere(s); }
        else if (cmd == "reduce") { stackReduce(s); }
        else if (cmd == "exit") break;
        else std::cout << "Unknown command.\n";
    }
}

template<typename T>
void queueInteractive() {
    Queue<T> q;
    std::string cmd;
    std::cout << "\n--- Queue commands ---\n";
    std::cout << "enqueue, dequeue, front, back, size, clear, print, concat, sub start end, find, split, map, where, reduce, exit\n";
    while (true) {
        std::cout << "queue> ";
        std::cin >> cmd;
        if (cmd == "enqueue") {
            T val = readValue<T>("  value: ");
            q.Enqueue(val);
            printQueue(q);
        }
        else if (cmd == "dequeue") {
            try {
                T val = q.Dequeue();
                std::cout << "Dequeued: " << val << std::endl;
                printQueue(q);
            }
            catch (const std::exception& e) {
                std::cout << "Error: " << e.what() << std::endl;
            }
        }
        else if (cmd == "front") {
            try { std::cout << "Front: " << q.Front() << std::endl; }
            catch (const std::exception& e) { std::cout << "Error: " << e.what() << std::endl; }
        }
        else if (cmd == "back") {
            try { std::cout << "Back: " << q.Back() << std::endl; }
            catch (const std::exception& e) { std::cout << "Error: " << e.what() << std::endl; }
        }
        else if (cmd == "size") { std::cout << "Size: " << q.Size() << std::endl; }
        else if (cmd == "clear") { q.Clear(); std::cout << "Cleared.\n"; }
        else if (cmd == "print") { printQueue(q); }
        else if (cmd == "concat") {
            if constexpr (std::is_same_v<T, Complex>) {
                std::cout << "Concat not supported for Complex.\n";
            }
            else {
                Queue<T> q2;
                if (readSequence(q2, "Enter elements for second queue")) {
                    auto* res = q.Concat(q2);
                    std::cout << "Concatenated: ";
                    printQueue(*res);
                    delete res;
                }
            }
        }
        else if (cmd == "sub") {
            int start, end;
            std::cout << "  start: "; std::cin >> start;
            std::cout << "  end: ";   std::cin >> end;
            if (std::cin.fail()) {
                std::cout << "Invalid indices. Please enter integers.\n";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                continue;
            }
            try {
                auto* sub = q.Subsequence(start, end);
                std::cout << "Subsequence: ";
                printQueue(*sub);
                delete sub;
            }
            catch (const std::exception& e) {
                std::cout << "Error: " << e.what() << std::endl;
            }
        }
        else if (cmd == "find") {
            if constexpr (std::is_same_v<T, Complex>) {
                std::cout << "Find not supported for Complex.\n";
            }
            else {
                Queue<T> pat;
                if (readSequence(pat, "Enter pattern elements")) {
                    int idx = q.IndexOfSubsequence(pat);
                    if (idx >= 0) std::cout << "Found at index " << idx << std::endl;
                    else std::cout << "Not found.\n";
                }
            }
        }
        else if (cmd == "split") { queueSplit(q); }
        else if (cmd == "map") { queueMap(q); }
        else if (cmd == "where") { queueWhere(q); }
        else if (cmd == "reduce") { queueReduce(q); }
        else if (cmd == "exit") break;
        else std::cout << "Unknown command.\n";
    }
}

template<typename T>
void polynomialInteractive() {
    Polynomial<T> p;
    std::string cmd;
    std::cout << "\n--- Polynomial commands ---\n";
    std::cout << "set deg coeff, print, eval x, add, mul_scalar scalar, mul_poly, compose, norm, exit\n";
    while (true) {
        std::cout << "poly> ";
        std::cin >> cmd;
        if (cmd == "set") {
            int deg;
            T coeff;
            std::cin >> deg;
            if (std::cin.fail()) {
                std::cout << "Invalid degree. Please enter an integer.\n";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                continue;
            }
            coeff = readValue<T>("  coefficient: ");
            if (std::cin.fail()) {
                std::cout << "Invalid coefficient. Please try again.\n";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                continue;
            }
            p.SetCoeff(deg, coeff);
            printPolynomial(p);
        }
        else if (cmd == "print") {
            printPolynomial(p);
        }
        else if (cmd == "eval") {
            T x;
            x = readValue<T>("  x = ");
            if (std::cin.fail()) {
                std::cout << "Invalid value. Please try again.\n";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                continue;
            }
            std::cout << "p(" << x << ") = " << p.Evaluate(x) << std::endl;
        }
        else if (cmd == "add") {
            Polynomial<T> q;
            std::cout << "Enter coefficients (deg coeff) for second polynomial, end with deg -1:\n";
            while (true) {
                int deg;
                T coeff;
                std::cin >> deg;
                if (std::cin.fail()) {
                    std::cout << "Invalid input. Aborting addition.\n";
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    break;
                }
                if (deg < 0) break;
                coeff = readValue<T>("  coeff: ");
                if (std::cin.fail()) {
                    std::cout << "Invalid coefficient. Aborting addition.\n";
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    break;
                }
                q.SetCoeff(deg, coeff);
            }
            p.Add(q);
            std::cout << "Result: ";
            printPolynomial(p);
        }
        else if (cmd == "mul_scalar") {
            T scalar;
            scalar = readValue<T>("  scalar: ");
            if (std::cin.fail()) {
                std::cout << "Invalid scalar. Please try again.\n";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                continue;
            }
            p.MultiplyScalar(scalar);
            printPolynomial(p);
        }
        else if (cmd == "mul_poly") {
            Polynomial<T> q;
            std::cout << "Enter coefficients (deg coeff) for second polynomial, end with deg -1:\n";
            while (true) {
                int deg;
                T coeff;
                std::cin >> deg;
                if (std::cin.fail()) {
                    std::cout << "Invalid input. Aborting multiplication.\n";
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    break;
                }
                if (deg < 0) break;
                coeff = readValue<T>("  coeff: ");
                if (std::cin.fail()) {
                    std::cout << "Invalid coefficient. Aborting multiplication.\n";
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    break;
                }
                q.SetCoeff(deg, coeff);
            }
            p = p * q;
            std::cout << "Product: ";
            printPolynomial(p);
        }
        else if (cmd == "compose") {
            Polynomial<T> inner;
            std::cout << "Enter coefficients (deg coeff) for inner polynomial, end with deg -1:\n";
            while (true) {
                int deg;
                T coeff;
                std::cin >> deg;
                if (std::cin.fail()) {
                    std::cout << "Invalid input. Aborting composition.\n";
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    break;
                }
                if (deg < 0) break;
                coeff = readValue<T>("  coeff: ");
                if (std::cin.fail()) {
                    std::cout << "Invalid coefficient. Aborting composition.\n";
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    break;
                }
                inner.SetCoeff(deg, coeff);
            }
            p = p.Compose(inner);
            std::cout << "Composed: ";
            printPolynomial(p);
        }
        else if (cmd == "norm") {
            std::cout << "Norm = " << p.Norm() << std::endl;
        }
        else if (cmd == "exit") break;
        else std::cout << "Unknown command.\n";
    }
}

// ----- Функции, вызываемые из main -----
void run_all_tests() {
    extern void run_stack_tests();
    extern void run_queue_tests();
    extern void run_polynomial_tests();
    run_stack_tests();
    run_queue_tests();
    run_polynomial_tests();
    std::cout << "\n========== ALL TESTS PASSED SUCCESSFULLY ==========\n";
}

void run_interactive() {
    std::cout << "\nInteractive mode.\n";
    std::cout << "Choose ADT:\n";
    std::cout << "1. Stack\n";
    std::cout << "2. Queue\n";
    std::cout << "3. Polynomial\n";
    std::cout << "Choice: ";
    int adt;
    std::cin >> adt;
    if (adt == 1) {
        std::cout << "Element type: 1-int, 2-double, 3-Complex, 4-string\n";
        int t; std::cin >> t;
        if (t == 1) stackInteractive<int>();
        else if (t == 2) stackInteractive<double>();
        else if (t == 3) stackInteractive<Complex>();
        else if (t == 4) stackInteractive<std::string>();
        else std::cout << "Invalid type.\n";
    }
    else if (adt == 2) {
        std::cout << "Element type: 1-int, 2-double, 3-Complex, 4-string\n";
        int t; std::cin >> t;
        if (t == 1) queueInteractive<int>();
        else if (t == 2) queueInteractive<double>();
        else if (t == 3) queueInteractive<Complex>();
        else if (t == 4) queueInteractive<std::string>();
        else std::cout << "Invalid type.\n";
    }
    else if (adt == 3) {
        std::cout << "Coefficient type: 1-int, 2-double, 3-Complex\n";
        int t; std::cin >> t;
        if (t == 1) polynomialInteractive<int>();
        else if (t == 2) polynomialInteractive<double>();
        else if (t == 3) polynomialInteractive<Complex>();
        else std::cout << "Invalid type.\n";
    }
    else {
        std::cout << "Invalid choice.\n";
    }
}