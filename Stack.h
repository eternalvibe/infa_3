#ifndef STACK_H
#define STACK_H

#include "MutableArraySequence.h"
#include <stdexcept>

template<typename T>
class Stack {
private:
    MutableArraySequence<T>* data;

public:
    // ---------- Конструкторы, деструктор, операторы ----------
    Stack() : data(new MutableArraySequence<T>()) {}
    Stack(const T* arr, int count) : data(new MutableArraySequence<T>(arr, count)) {}
    Stack(std::initializer_list<T> list) : data(new MutableArraySequence<T>()) {
        for (const auto& item : list) data->Append(item);
    }
    Stack(const Stack& other) : data(new MutableArraySequence<T>(*other.data)) {}
    Stack(Stack&& other) noexcept : data(other.data) {
        other.data = new MutableArraySequence<T>();
    }
    ~Stack() { delete data; }

    Stack& operator=(const Stack& other) {
        if (this != &other) {
            delete data;
            data = new MutableArraySequence<T>(*other.data);
        }
        return *this;
    }
    Stack& operator=(Stack&& other) noexcept {
        if (this != &other) {
            delete data;
            data = other.data;
            other.data = new MutableArraySequence<T>();
        }
        return *this;
    }

    // ---------- Базовые операции стека ----------
    void Push(const T& item) { data->Append(item); }
    T Pop() {
        if (IsEmpty()) throw std::out_of_range("Stack is empty");
        T last = data->GetLast();
        data->RemoveLast();
        return last;
    }
    T& Top() {
        if (IsEmpty()) throw std::out_of_range("Stack is empty");
        return (*data)[data->GetLength() - 1];
    }
    const T& Top() const {
        if (IsEmpty()) throw std::out_of_range("Stack is empty");
        return data->GetLast();
    }
    bool IsEmpty() const { return data->GetLength() == 0; }
    size_t Size() const { return data->GetLength(); }
    void Clear() { delete data; data = new MutableArraySequence<T>(); }

    // ---------- Map, Where, Reduce ----------
    Stack<T>* Map(T(*func)(T)) const {
        Stack<T>* newStack = new Stack<T>();
        delete newStack->data;
        newStack->data = data->Map(func);
        return newStack;
    }
    Stack<T>* Where(bool (*func)(T)) const {
        Stack<T>* newStack = new Stack<T>();
        delete newStack->data;
        newStack->data = data->Where(func);
        return newStack;
    }
    T Reduce(T(*func)(T, T), T start) const {
        return data->Reduce(func, start);
    }

    // Конкатенация
    Stack<T>* Concat(const Stack<T>& other) const {
        Stack<T>* result = new Stack<T>();
        delete result->data;
        result->data = new MutableArraySequence<T>(*data);
        result->data->Concat(*other.data);
        return result;
    }

    // Извлечение подпоследовательности
    Stack<T>* Subsequence(int start, int end) const {
        Stack<T>* result = new Stack<T>();
        delete result->data;
        result->data = data->GetSubsequence(start, end);
        return result;
    }

    // Поиск первого вхождения подпоследовательности
    int IndexOfSubsequence(const Stack<T>& sub) const {
        const int n = data->GetLength();
        const int m = sub.Size();
        if (m == 0) return 0;
        if (m > n) return -1;
        for (int i = 0; i <= n - m; ++i) {
            bool match = true;
            for (int j = 0; j < m; ++j) {
                if (data->Get(i + j) != sub.data->Get(j)) {
                    match = false;
                    break;
                }
            }
            if (match) return i;
        }
        return -1;
    }

    // Доступ к элементу по индексу (чтение)
    T operator[](int index) const { return data->Get(index); }

};

#endif