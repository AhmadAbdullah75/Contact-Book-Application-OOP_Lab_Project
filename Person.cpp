#include "Person.h"

Person::Person() : id(0), first_name(""), last_name("") {}

Person::Person(int id, string first_name, string last_name)
    : id(id), first_name(first_name), last_name(last_name) {}

Person::~Person() {}

void Person::setId(int id) {
    this->id = id;
}

int Person::getId() const {
    return id;
}

void Person::setFirstName(string first_name) {
    if (!first_name.empty()) {
        this->first_name = first_name;
    }
}

string Person::getFirstName() const {
    return first_name;
}

void Person::setLastName(string last_name) {
    if (!last_name.empty()) {
        this->last_name = last_name;
    }
}

string Person::getLastName() const {
    return last_name;
}
