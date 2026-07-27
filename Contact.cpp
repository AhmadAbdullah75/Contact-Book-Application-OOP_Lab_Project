#include "Contact.h"
#include <iostream>

// Base Contact Constructors
Contact::Contact() : Person(0, "", ""), mobile_number(""), email_address(""), address(nullptr), group_name("No Group"), view_count(0) {}

Contact::Contact(string first_name, string last_name, string mobile_number, string email_address, Address* address)
    : Person(0, first_name, last_name), mobile_number(""), email_address(""), address(nullptr), group_name("No Group"), view_count(0) {
    setMobileNumber(mobile_number);
    setEmail(email_address);
    setAddress(address);
}

Contact::Contact(int id, string first_name, string last_name, string mobile_number, string email_address, Address* address)
    : Person(id, first_name, last_name), mobile_number(""), email_address(""), address(nullptr), group_name("No Group"), view_count(0) {
    setMobileNumber(mobile_number);
    setEmail(email_address);
    setAddress(address);
}

// Copy Constructor
Contact::Contact(const Contact& other) : Person(other.id, other.first_name, other.last_name) {
    mobile_number = other.mobile_number;
    email_address = other.email_address;
    group_name = other.group_name;
    view_count = other.view_count;
    if (other.address != nullptr) {
        address = other.address->copy_address();
    } else {
        address = nullptr;
    }
}

// Assignment Operator
Contact& Contact::operator=(const Contact& other) {
    if (this != &other) {
        id = other.id;
        first_name = other.first_name;
        last_name = other.last_name;
        mobile_number = other.mobile_number;
        email_address = other.email_address;
        group_name = other.group_name;
        view_count = other.view_count;

        delete address;
        if (other.address != nullptr) {
            address = other.address->copy_address();
        } else {
            address = nullptr;
        }
    }
    return *this;
}

// Destructor
Contact::~Contact() {
    delete address;
    address = nullptr;
}

void Contact::setMobileNumber(string mobile_number) {
    if (mobile_number.length() == 11) {
        this->mobile_number = mobile_number;
    } else {
        // Fallback for valid storage while warning if necessary
        this->mobile_number = mobile_number;
    }
}

void Contact::setEmail(string email_address) {
    if (!email_address.empty()) {
        this->email_address = email_address;
    }
}

void Contact::setAddress(Address* address) {
    if (this->address != address) {
        delete this->address;
        this->address = address;
    }
}

void Contact::setGroup(string group) {
    if (!group.empty()) {
        this->group_name = group;
    }
}

void Contact::setViewCount(int count) {
    this->view_count = count;
}

void Contact::incrementViewCount() {
    this->view_count++;
}

string Contact::getMobileNumber() const {
    return mobile_number;
}

string Contact::getEmail() const {
    return email_address;
}

string Contact::getGroup() const {
    return group_name;
}

int Contact::getViewCount() const {
    return view_count;
}

Address Contact::getAddress() const {
    if (address != nullptr) {
        return *address;
    }
    return Address();
}

Address* Contact::getAddressPtr() const {
    return address;
}

bool Contact::equals(const Contact& contact) const {
    bool addr_match = false;
    if (this->address == nullptr && contact.address == nullptr) {
        addr_match = true;
    } else if (this->address != nullptr && contact.address != nullptr) {
        addr_match = this->address->equals(*contact.address);
    }

    return (addr_match &&
            this->first_name == contact.first_name &&
            this->last_name == contact.last_name &&
            this->email_address == contact.email_address &&
            this->mobile_number == contact.mobile_number);
}

Contact* Contact::copy_contact() const {
    Address* copiedAddress = (address != nullptr) ? address->copy_address() : nullptr;
    Contact* copied = new Contact(id, first_name, last_name, mobile_number, email_address, copiedAddress);
    copied->setGroup(group_name);
    copied->setViewCount(view_count);
    return copied;
}

void Contact::print_details() const {
    cout << "---------------------------------------" << endl;
    cout << "ID: " << id << endl;
    cout << "Type: " << get_contact_type() << endl;
    cout << "First Name: " << first_name << endl;
    cout << "Last Name: " << last_name << endl;
    cout << "Mobile: " << mobile_number << endl;
    cout << "Email: " << email_address << endl;
    cout << "Group: " << group_name << endl;
    cout << "View Count: " << view_count << endl;
    if (address != nullptr) {
        address->print_address();
    } else {
        cout << "Address: None" << endl;
    }
    cout << "---------------------------------------" << endl;
}

string Contact::get_contact_type() const {
    return "Standard Contact";
}

Person* Contact::clone() const {
    return copy_contact();
}

bool Contact::operator==(const Contact& other) const {
    return equals(other);
}

bool Contact::operator!=(const Contact& other) const {
    return !(*this == other);
}

ostream& operator<<(ostream& os, const Contact& contact) {
    os << contact.id << "," << contact.first_name << "," << contact.last_name << ","
       << contact.mobile_number << "," << contact.email_address << "," << contact.group_name << "," << contact.view_count;
    return os;
}

istream& operator>>(istream& is, Contact& contact) {
    cout << "Enter First Name: ";
    is >> contact.first_name;
    cout << "Enter Last Name: ";
    is >> contact.last_name;
    cout << "Enter Mobile Number: ";
    is >> contact.mobile_number;
    cout << "Enter Email Address: ";
    is >> contact.email_address;
    cout << "Enter Address Details:" << endl;
    Address* new_addr = new Address();
    is >> *new_addr;
    contact.setAddress(new_addr);
    return is;
}

// PersonalContact Implementation
PersonalContact::PersonalContact() : Contact(), date_of_birth("N/A"), relationship("Friend") {}

PersonalContact::PersonalContact(int id, string first_name, string last_name, string mobile_number, string email_address, Address* address, string dob, string rel)
    : Contact(id, first_name, last_name, mobile_number, email_address, address), date_of_birth(dob), relationship(rel) {}

void PersonalContact::setDateOfBirth(string dob) { date_of_birth = dob; }
void PersonalContact::setRelationship(string rel) { relationship = rel; }
string PersonalContact::getDateOfBirth() const { return date_of_birth; }
string PersonalContact::getRelationship() const { return relationship; }

void PersonalContact::print_details() const {
    Contact::print_details();
    cout << "DOB: " << date_of_birth << " | Relationship: " << relationship << endl;
}

string PersonalContact::get_contact_type() const {
    return "Personal Contact";
}

Person* PersonalContact::clone() const {
    Address* addr = (getAddressPtr() != nullptr) ? getAddressPtr()->copy_address() : nullptr;
    PersonalContact* pc = new PersonalContact(getId(), getFirstName(), getLastName(), getMobileNumber(), getEmail(), addr, date_of_birth, relationship);
    pc->setGroup(getGroup());
    pc->setViewCount(getViewCount());
    return pc;
}

// WorkContact Implementation
WorkContact::WorkContact() : Contact(), company("N/A"), job_title("N/A") {}

WorkContact::WorkContact(int id, string first_name, string last_name, string mobile_number, string email_address, Address* address, string company, string job_title)
    : Contact(id, first_name, last_name, mobile_number, email_address, address), company(company), job_title(job_title) {}

void WorkContact::setCompany(string comp) { company = comp; }
void WorkContact::setJobTitle(string title) { job_title = title; }
string WorkContact::getCompany() const { return company; }
string WorkContact::getJobTitle() const { return job_title; }

void WorkContact::print_details() const {
    Contact::print_details();
    cout << "Company: " << company << " | Job Title: " << job_title << endl;
}

string WorkContact::get_contact_type() const {
    return "Work Contact";
}

Person* WorkContact::clone() const {
    Address* addr = (getAddressPtr() != nullptr) ? getAddressPtr()->copy_address() : nullptr;
    WorkContact* wc = new WorkContact(getId(), getFirstName(), getLastName(), getMobileNumber(), getEmail(), addr, company, job_title);
    wc->setGroup(getGroup());
    wc->setViewCount(getViewCount());
    return wc;
}