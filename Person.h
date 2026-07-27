#ifndef PERSON_H
#define PERSON_H

#include <iostream>
#include <string>

using namespace std;

class Person {
protected:
    int id;
    string first_name;
    string last_name;

public:
    Person();
    Person(int id, string first_name, string last_name);
    virtual ~Person();

    void setId(int id);
    int getId() const;

    void setFirstName(string first_name);
    string getFirstName() const;

    void setLastName(string last_name);
    string getLastName() const;

    virtual void print_details() const = 0;
    virtual string get_contact_type() const = 0;
    virtual Person* clone() const = 0;
};

#endif // PERSON_H
