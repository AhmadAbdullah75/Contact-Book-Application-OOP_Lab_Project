#ifndef CONTACT_H
#define CONTACT_H

#include <iostream>
#include <string>
#include "Person.h"
#include "Address.h"

using namespace std;

class Contact : public Person {
private:
    string mobile_number;
    string email_address;
    Address* address;
    string group_name;
    int view_count;

public:
    Contact();
    Contact(string first_name, string last_name, string mobile_number, string email_address, Address* address);
    Contact(int id, string first_name, string last_name, string mobile_number, string email_address, Address* address);

    // Copy Constructor & Assignment Operator (Rule of Three)
    Contact(const Contact& other);
    Contact& operator=(const Contact& other);

    // Destructor
    virtual ~Contact();

    // Equals & Copy
    bool equals(const Contact& contact) const;
    Contact* copy_contact() const;

    // Getters and Setters
    void setMobileNumber(string m);
    void setEmail(string e);
    void setAddress(Address* addr);
    void setGroup(string group);
    void setViewCount(int count);
    void incrementViewCount();

    string getMobileNumber() const;
    string getEmail() const;
    string getGroup() const;
    int getViewCount() const;
    Address getAddress() const;
    Address* getAddressPtr() const;

    // Polymorphic implementations
    virtual void print_details() const override;
    virtual string get_contact_type() const override;
    virtual Person* clone() const override;

    // Operators
    bool operator==(const Contact& other) const;
    bool operator!=(const Contact& other) const;

    friend ostream& operator<<(ostream& os, const Contact& contact);
    friend istream& operator>>(istream& is, Contact& contact);
};

// Polymorphic Derived Class 1: Personal Contact
class PersonalContact : public Contact {
private:
    string date_of_birth;
    string relationship;

public:
    PersonalContact();
    PersonalContact(int id, string first_name, string last_name, string mobile_number, string email_address, Address* address, string dob, string rel);

    void setDateOfBirth(string dob);
    void setRelationship(string rel);
    string getDateOfBirth() const;
    string getRelationship() const;

    virtual void print_details() const override;
    virtual string get_contact_type() const override;
    virtual Person* clone() const override;
};

// Polymorphic Derived Class 2: Work Contact
class WorkContact : public Contact {
private:
    string company;
    string job_title;

public:
    WorkContact();
    WorkContact(int id, string first_name, string last_name, string mobile_number, string email_address, Address* address, string company, string job_title);

    void setCompany(string comp);
    void setJobTitle(string title);
    string getCompany() const;
    string getJobTitle() const;

    virtual void print_details() const override;
    virtual string get_contact_type() const override;
    virtual Person* clone() const override;
};

#endif // CONTACT_H