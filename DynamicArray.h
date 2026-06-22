#ifndef LAB2_DYNAMICARRAY_H
#define LAB2_DYNAMICARRAY_H

#include "ICollection.h"
#include <cstddef>
#include <stdexcept>

template<typename T>
class DynamicArray : public ICollection<T> {
    T* data;
    size_t size;

public:
    // Копирование элементов из переданного массива
    DynamicArray(T* items, size_t count) : size(count) {
        if (count > 0) {
            data = new T[count];
            for (size_t i = 0; i < count; ++i)
                data[i] = items[i];
        }
        else {
            data = nullptr;
        }
    }
    DynamicArray(const T* items, size_t count) : size(count) {
        if (count > 0) {
            data = new T[count];
            for (size_t i = 0; i < count; ++i)
                data[i] = items[i];
        }
        else {
            data = nullptr;
        }
    }
    // Создание и инициализация значениями по умолчанию
    explicit DynamicArray(size_t newSize) : size(newSize) {
        if (newSize > 0) {
            data = new T[newSize];
            for (size_t i = 0; i < newSize; ++i)
                data[i] = T();
        }
        else {
            data = nullptr;
        }
    }

    DynamicArray(const DynamicArray<T>& other) : size(other.size) {
        if (size > 0) {
            data = new T[size];
            for (size_t i = 0; i < size; ++i)
                data[i] = other.data[i];
        }
        else {
            data = nullptr;
        }
    }

    DynamicArray(DynamicArray<T>&& other) noexcept : data(other.data), size(other.size) {
        other.data = nullptr;
        other.size = 0;
    }
    // Копирующее присваивание
    DynamicArray& operator=(const DynamicArray<T>& other) {
        if (this != &other) {
            delete[] data;
            size = other.size;
            data = new T[size];
            for (size_t i = 0; i < size; ++i)
                data[i] = other.data[i];
        }
        return *this;
    }

    ~DynamicArray() { delete[] data; }

    T Get(size_t index) const override {
        if (index >= size)
            throw std::out_of_range("Index out of range");
        return data[index];
    }

    void Set(size_t index, T value) {
        if (index >= size)
            throw std::out_of_range("Index out of range");
        data[index] = value;
    }

    size_t GetSize() const { return size; }
    size_t GetCount() const override { return size; }
    // Виртуальное копирование
    ICollection<T>* Clone() const override {
        return new DynamicArray<T>(*this);
    }
    // Выделение, копирование, инициализация
    void Resize(size_t newSize) {
        T* newData = nullptr;
        if (newSize > 0) {
            newData = new T[newSize];
            size_t copyCount = (newSize < size) ? newSize : size;
            for (size_t i = 0; i < copyCount; ++i)
                newData[i] = data[i];
            for (size_t i = copyCount; i < newSize; ++i)
                newData[i] = T();
        }
        delete[] data;
        data = newData;
        size = newSize;
    }

    T& operator[](size_t index) {
        if (index >= size)
            throw std::out_of_range("Index out of range");
        return data[index];
    }

    const T& operator[](size_t index) const {
        if (index >= size)
            throw std::out_of_range("Index out of range");
        return data[index];
    }
};

#endif