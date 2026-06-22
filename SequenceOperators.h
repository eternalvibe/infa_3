#ifndef LAB2_SEQUENCEOPERATORS_H
#define LAB2_SEQUENCEOPERATORS_H

#include "Sequence.h"
#include <iostream>
// Конкатенация
template<typename T>
Sequence<T>* operator+(const Sequence<T>& a, const Sequence<T>& b) {
    Sequence<T>* clone = a.Clone();
    Sequence<T>* result = clone->Concat(b);
    return result;
}
// Поэлементное сравнение
template<typename T>
bool operator==(const Sequence<T>& a, const Sequence<T>& b) {
    if (a.GetLength() != b.GetLength()) return false;
    for (int i = 0; i < a.GetLength(); ++i)
        if (!(a[i] == b[i])) return false;
    return true;
}
// "Не равно"
template<typename T>
bool operator!=(const Sequence<T>& a, const Sequence<T>& b) {
    return !(a == b);
}
// Вывод
template<typename T>
std::ostream& operator<<(std::ostream& os, const Sequence<T>& seq) {
    os << "[";
    for (int i = 0; i < seq.GetLength(); ++i) {
        if (i > 0) os << ", ";
        os << seq[i];
    }
    os << "]";
    return os;
}

#endif