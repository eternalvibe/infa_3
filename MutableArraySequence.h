#ifndef LAB2_MUTABLEARRAYSEQUENCE_H
#define LAB2_MUTABLEARRAYSEQUENCE_H

#include "Sequence.h"
#include "DynamicArray.h"
#include <stdexcept>

template<typename T>
class MutableArraySequence : public Sequence<T> {
private:
    DynamicArray<T>* items;

    // Вспомогательные методы модификации (внутренние)
    MutableArraySequence<T>* AppendInternal(const T& item) {
        items->Resize(items->GetSize() + 1);
        items->Set(items->GetSize() - 1, item);
        return this;
    }
    MutableArraySequence<T>* PrependInternal(const T& item) {
        size_t oldSize = items->GetSize();
        items->Resize(oldSize + 1);
        for (size_t i = oldSize; i > 0; --i)
            items->Set(i, items->Get(i - 1));
        items->Set(0, item);
        return this;
    }
    MutableArraySequence<T>* InsertAtInternal(const T& item, int index) {
        size_t sz = items->GetSize();
        if (index < 0 || index > static_cast<int>(sz))
            throw std::out_of_range("Index out of range");
        items->Resize(sz + 1);
        for (size_t i = sz; i > static_cast<size_t>(index); --i)
            items->Set(i, items->Get(i - 1));
        items->Set(index, item);
        return this;
    }
    MutableArraySequence<T>* ConcatInternal(const Sequence<T>& other) {
        size_t oldSize = items->GetSize();
        int otherLen = other.GetLength();
        items->Resize(oldSize + otherLen);
        for (int i = 0; i < otherLen; ++i)
            items->Set(oldSize + i, other.Get(i));
        return this;
    }
public:
    // Конструкторы
    MutableArraySequence() : items(new DynamicArray<T>(0)) {}
    MutableArraySequence(T* arr, int count) : items(new DynamicArray<T>(arr, count)) {}
    MutableArraySequence(const T* arr, int count) : items(new DynamicArray<T>(arr, count)) {}
    MutableArraySequence(const DynamicArray<T>& arr) : items(new DynamicArray<T>(arr)) {}
    MutableArraySequence(const MutableArraySequence& other) : items(new DynamicArray<T>(*other.items)) {}
    ~MutableArraySequence() { delete items; }

    // Операторы присваивания
    MutableArraySequence& operator=(const MutableArraySequence& other) {
        if (this != &other) {
            delete items;
            items = new DynamicArray<T>(*other.items);
        }
        return *this;
    }

    // Методы интерфейса Sequence
    T GetFirst() const override {
        if (items->GetSize() == 0) throw std::out_of_range("Empty sequence");
        return items->Get(0);
    }
    T GetLast() const override {
        size_t sz = items->GetSize();
        if (sz == 0) throw std::out_of_range("Empty sequence");
        return items->Get(sz - 1);
    }
    T Get(int index) const override { return items->Get(index); }
    int GetLength() const override { return static_cast<int>(items->GetSize()); }

    MutableArraySequence<T>* GetSubsequence(int start, int end) const override {
        size_t sz = items->GetSize();
        if (start < 0 || end < start || static_cast<size_t>(end) > sz)
            throw std::out_of_range("Index out of range");
        auto* res = new MutableArraySequence<T>();
        res->items->Resize(end - start);
        for (int i = start; i < end; ++i)
            res->items->Set(i - start, items->Get(i));
        return res;
    }
    // Модифицирующие операции (работают на месте)
    Sequence<T>* Append(T item) override {
        return AppendInternal(item);
    }
    Sequence<T>* Prepend(T item) override {
        return PrependInternal(item);
    }
    Sequence<T>* InsertAt(T item, int index) override {
        return InsertAtInternal(item, index);
    }
    Sequence<T>* Concat(const Sequence<T>& other) override {
        return ConcatInternal(other);
    }

    // Map, Where, Reduce (создают новые объекты)
    MutableArraySequence<T>* Map(T(*func)(T)) override {
        auto* newSeq = new MutableArraySequence<T>();
        for (size_t i = 0; i < items->GetSize(); ++i)
            newSeq->Append(func(items->Get(i)));
        return newSeq;
    }
    MutableArraySequence<T>* Where(bool (*func)(T)) override {
        auto* newSeq = new MutableArraySequence<T>();
        for (size_t i = 0; i < items->GetSize(); ++i) {
            T val = items->Get(i);
            if (func(val)) newSeq->Append(val);
        }
        return newSeq;
    }
    T Reduce(T(*func)(T, T), T start) override {
        T accum = start;
        for (size_t i = 0; i < items->GetSize(); ++i)
            accum = func(accum, items->Get(i));
        return accum;
    }

    // Специальные методы
    MutableArraySequence<T>* Clone() const override {
        return new MutableArraySequence<T>(*this);
    }
    MutableArraySequence<T>* CreateEmpty() const override {
        return new MutableArraySequence<T>();
    }

    // Методы удаления для 3 лабы
    void RemoveFirst() {
        if (GetLength() == 0) throw std::out_of_range("Empty sequence");
        for (int i = 1; i < GetLength(); ++i)
            (*items)[i - 1] = (*items)[i];
        items->Resize(GetLength() - 1);
    }
    void RemoveLast() {
        if (GetLength() == 0) throw std::out_of_range("Empty sequence");
        items->Resize(GetLength() - 1);
    }

    // Неконстантный доступ
    T& operator[](int index) { return (*items)[index]; }
    const T& operator[](int index) const { return (*items)[index]; }
};

#endif