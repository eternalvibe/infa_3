#ifndef FUNCTIONWRAPPER_H
#define FUNCTIONWRAPPER_H

#include <iostream>

template<typename Ret, typename Arg>
class FuncWrapper {
    Ret(*func)(Arg);
public:
    FuncWrapper(Ret(*f)(Arg) = nullptr) : func(f) {}
    Ret operator()(Arg x) const { return func(x); }
    bool operator==(const FuncWrapper& other) const { return func == other.func; }
    bool operator!=(const FuncWrapper& other) const { return !(*this == other); }
    friend std::ostream& operator<<(std::ostream& os, const FuncWrapper& fw) {
        os << reinterpret_cast<const void*>(fw.func);
        return os;
    }
};

#endif