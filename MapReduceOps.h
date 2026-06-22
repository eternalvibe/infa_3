#ifndef LAB2_MAPREDUCEOPS_H
#define LAB2_MAPREDUCEOPS_H

#include "Sequence.h"
#include "MutableArraySequence.h"
#include <algorithm>   // std::min
#include <utility>     // std::pair
#include <stdexcept>

namespace mapreduce {
    // Skip (пропуск первых count элементов)
    template<typename T>
    Sequence<T>* Skip(const Sequence<T>& seq, int count) {
        if (count < 0) count = 0;
        int len = seq.GetLength();
        if (count >= len) return seq.CreateEmpty();
        auto* result = seq.GetSubsequence(count, len);
        return result;
    }
    // Split (разбиение последовательности)
    template<typename T>
    Sequence<Sequence<T>*>* Split(const Sequence<T>& seq, T delimiter) {
        auto* outer = new MutableArraySequence<Sequence<T>*>();
        auto* current = seq.CreateEmpty();
        for (int i = 0; i < seq.GetLength(); ++i) {
            if (seq[i] == delimiter) {
                outer->Append(current);
                current = seq.CreateEmpty();
            }
            else {
                current->Append(seq[i]);
            }
        }
        outer->Append(current);
        return outer;
    }
    // Slice (замена фрагмента)
    template<typename T>
    Sequence<T>* Slice(const Sequence<T>& seq, int start, int count, const Sequence<T>* replacement = nullptr) {
        int len = seq.GetLength();
        if (start < 0) start = len + start;
        if (start < 0 || start > len) throw std::out_of_range("Index out of range");;
        int end = start + count;
        if (end > len) end = len;

        auto* result = seq.CreateEmpty();
        for (int i = 0; i < start; ++i)
            result->Append(seq[i]);
        if (replacement) {
            for (int i = 0; i < replacement->GetLength(); ++i)
                result->Append((*replacement)[i]);
        }
        for (int i = end; i < len; ++i)
            result->Append(seq[i]);
        return result;
    }
    // Zip: кортеж списков -> список кортежей
    template<typename T>
    std::pair<Sequence<T>*, Sequence<T>*> Zip(const Sequence<T>& a, const Sequence<T>& b) {
        int len = std::min(a.GetLength(), b.GetLength());
        auto* result = new MutableArraySequence<Tuple<T, T>>();
        for (int i = 0; i < len; ++i)
            result->Append(Tuple<T, T>(a[i], b[i]));
        return result;
    }
    // Unzip: список кортежей -> кортеж списков
    template<typename T>
    std::pair<Sequence<T>*, Sequence<T>*> Unzip(const std::pair<Sequence<T>&, Sequence<T>&> zipped) {
        // явно создаем нужную реализацию дл€ элементов
        auto* first = new MutableArraySequence<T>();
        auto* second = new MutableArraySequence<T>();
        for (int i = 0; i < zipped.GetLength(); ++i) {
            auto tup = zipped[i];
            first->Append(tup.first);
            second->Append(tup.second);
        }
        return { first, second };
    }
    // FlatMap
    template<typename T>
    Sequence<T>* FlatMap(const Sequence<T>& seq, Sequence<T>* (*func)(const T&)) {
        auto* result = seq.CreateEmpty();
        for (int i = 0; i < seq.GetLength(); ++i) {
            Sequence<T>* sub = func(seq[i]);
            for (int j = 0; j < sub->GetLength(); ++j)
                result->Append((*sub)[j]);
            delete sub;
        }
        return result;
    }
    // Range (последовательность чисел)
    template<typename T>
    Sequence<T>* Range(T start, int count) {
        auto* seq = new MutableArraySequence<T>();
        for (int i = 0; i < count; ++i)
            seq->Append(start + i);
        return seq;
    }

} // namespace mapreduce

#endif