#include "Address.h"

Address::Address() {
    house = "";
    street = "";
    city = "";
    country = "";
}

Address::Address(string house, string street, string city, string country) {
    this->house = house;
    this->street = street;
    this->city = city;
    this->country = country;
}

void Address::setHouse(string house) {
    this->house = house;
}

void Address::setStreet(string street) {
    this->street = street;
}

void Address::setCity(string city) {
    this->city = city;
}

void Address::setCountry(string country) {
    this->country = country;
}

string Address::getHouse() const {
    return house;
}

string Address::getStreet() const {
    return street;
}

string Address::getCity() const {
    return city;
}

string Address::getCountry() const {
    return country;
}

bool Address::equals(const Address& address) const {
    return (this->house == address.house &&
            this->street == address.street &&
            this->city == address.city &&
            this->country == address.country);
}

void Address::print_address() const {
    cout << "Address: House: " << house << "\tStreet: " << street
         << "\tCity: " << city << "\tCountry: " << country << endl;
}

Address* Address::copy_address() const {
    return new Address(house, street, city, country);
}

bool Address::operator==(const Address& other) const {
    return equals(other);
}

bool Address::operator!=(const Address& other) const {
    return !(*this == other);
}

ostream& operator<<(ostream& os, const Address& addr) {
    os << addr.house << ", " << addr.street << ", " << addr.city << ", " << addr.country;
    return os;
}

istream& operator>>(istream& is, Address& addr) {
    cout << "Enter House no.: ";
    is >> addr.house;
    cout << "Enter Street no.: ";
    is >> addr.street;
    cout << "Enter City: ";
    is >> addr.city;
    cout << "Enter Country: ";
    is >> addr.country;
    return is;
}