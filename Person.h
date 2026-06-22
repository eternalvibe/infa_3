#ifndef PERSON_H
#define PERSON_H

#include <string>

class Person {
    std::string name;
    int id;
public:
    Person(const std::string& n = "", int i = 0) : name(n), id(i) {}
    std::string GetName() const { return name; }
    int GetID() const { return id; }
    bool operator==(const Person& other) const { return id == other.id && name == other.name; }
    bool operator!=(const Person& other) const { return !(*this == other); }
};

// ƒл€ удобства, Student и Teacher Ц просто синонимы (или можно добавить разные пол€)
using Student = Person;
using Teacher = Person;

#endif