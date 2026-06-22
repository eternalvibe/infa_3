#ifndef QUEUE_H
#define QUEUE_H

#include "MutableArraySequence.h"
#include <utility>   // для std::pair

template<typename T>
class Queue {
private:
    MutableArraySequence<T>* data;

public:
    // ---------- Конструкторы, деструктор, операторы присваивания ----------
    Queue() : data(new MutableArraySequence<T>()) {}
    Queue(const T* arr, int count) : data(new MutableArraySequence<T>(arr, count)) {}
    Queue(std::initializer_list<T> list) : data(new MutableArraySequence<T>()) {
        for (const auto& item : list) data->Append(item);
    }
    Queue(const Queue& other) : data(new MutableArraySequence<T>(*other.data)) {}
    Queue(Queue&& other) noexcept : data(other.data) {
        other.data = new MutableArraySequence<T>();
    }
    ~Queue() { delete data; }

    Queue& operator=(const Queue& other) {
        if (this != &other) {
            delete data;
            data = new MutableArraySequence<T>(*other.data);
        }
        return *this;
    }
    Queue& operator=(Queue&& other) noexcept {
        if (this != &other) {
            delete data;
            data = other.data;
            other.data = new MutableArraySequence<T>();
        }
        return *this;
    }

    // ---------- Базовые операции очереди ----------
    void Enqueue(const T& item) { data->Append(item); }
    T Dequeue() {
        if (IsEmpty()) throw std::out_of_range("Queue is empty");
        T first = data->GetFirst();
        data->RemoveFirst();
        return first;
    }
    T& Front() {
        if (IsEmpty()) throw std::out_of_range("Queue is empty");
        return (*data)[0];
    }
    const T& Front() const {
        if (IsEmpty()) throw std::out_of_range("Queue is empty");
        return data->Get(0);
    }
    T& Back() {
        if (IsEmpty()) throw std::out_of_range("Queue is empty");
        return (*data)[data->GetLength() - 1];
    }
    const T& Back() const {
        if (IsEmpty()) throw std::out_of_range("Queue is empty");
        return data->Get(data->GetLength() - 1);
    }
    bool IsEmpty() const { return data->GetLength() == 0; }
    size_t Size() const { return data->GetLength(); }
    void Clear() { delete data; data = new MutableArraySequence<T>(); }

    // ---------- Map, Where, Reduce ----------
    Queue<T>* Map(T(*func)(T)) const {
        Queue<T>* newQueue = new Queue<T>();
        delete newQueue->data;
        newQueue->data = data->Map(func);
        return newQueue;
    }
    Queue<T>* Where(bool (*func)(T)) const {
        Queue<T>* newQueue = new Queue<T>();
        delete newQueue->data;
        newQueue->data = data->Where(func);
        return newQueue;
    }
    T Reduce(T(*func)(T, T), T start) const {
        return data->Reduce(func, start);
    }

    // Конкатенация
    Queue<T>* Concat(const Queue<T>& other) const {
        Queue<T>* result = new Queue<T>();
        delete result->data;
        result->data = new MutableArraySequence<T>(*data);
        result->data->Concat(*other.data);
        return result;
    }

    // Извлечение подпоследовательности
    Queue<T>* Subsequence(int start, int end) const {
        Queue<T>* result = new Queue<T>();
        delete result->data;
        result->data = data->GetSubsequence(start, end);
        return result;
    }

    // Поиск первого вхождения подпоследовательности
    int IndexOfSubsequence(const Queue<T>& sub) const {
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

    // Разделение на две очереди
    std::pair<Queue<T>*, Queue<T>*> Split(bool (*predicate)(T)) const {
        Queue<T>* trueQueue = new Queue<T>();
        Queue<T>* falseQueue = new Queue<T>();
        for (int i = 0; i < data->GetLength(); ++i) {
            T val = data->Get(i);
            if (predicate(val))
                trueQueue->Enqueue(val);
            else
                falseQueue->Enqueue(val);
        }
        return { trueQueue, falseQueue };
    }

    // Доступ к элементу по индексу (чтение)
    T operator[](int index) const { return data->Get(index); }

};

#endif