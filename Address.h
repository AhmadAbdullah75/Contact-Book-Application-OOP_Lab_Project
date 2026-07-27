#ifndef ADDRESS_H
#define ADDRESS_H

#include <iostream>
#include <string>

using namespace std;

class Address {
private:
    string house;
    string street;
    string city;
    string country;

public:
    Address();
    Address(string house, string street, string city, string country);

    bool equals(const Address& address) const;
    void print_address() const;
    Address* copy_address() const;

    void setHouse(string h);
    void setStreet(string s);
    void setCity(string c);
    void setCountry(string co);

    string getHouse() const;
    string getStreet() const;
    string getCity() const;
    string getCountry() const;

    bool operator==(const Address& other) const;
    bool operator!=(const Address& other) const;

    friend ostream& operator<<(ostream& os, const Address& addr);
    friend istream& operator>>(istream& is, Address& addr);
};

#endif // ADDRESS_H
