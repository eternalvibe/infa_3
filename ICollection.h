#ifndef LAB2_ICOLLECTION_H
#define LAB2_ICOLLECTION_H

#include <cstddef>

template<typename T>
class ICollection {
public:
    virtual ~ICollection() = default;

    virtual T Get(size_t index) const = 0;
    virtual size_t GetCount() const = 0;

    virtual ICollection<T>* Clone() const = 0;
};

#endif