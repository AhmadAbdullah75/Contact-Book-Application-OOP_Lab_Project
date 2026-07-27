#include <iostream>
#include <string>
#include "Address.h"
#include "Person.h"
#include "Contact.h"
#include "ContactsBook.h"

using namespace std;

void display_main_menu() {
    cout << "\n=======================================================" << endl;
    cout << "          CONTACT BOOK APPLICATION ENGINE              " << endl;
    cout << "=======================================================" << endl;
    cout << " 1. Add New Contact (Standard / Personal / Work)" << endl;
    cout << " 2. View & Manage Contact Details (View/Update/Delete)" << endl;
    cout << " 3. Merge Duplicate Contacts" << endl;
    cout << " 4. Store To File (Save)" << endl;
    cout << " 5. Load From File (Load)" << endl;
    cout << " 6. Print Contacts Sorted (By First or Last Name)" << endl;
    cout << " 7. Print All Contacts" << endl;
    cout << " 8. Search Contacts (By Name, Phone, or Address)" << endl;
    cout << " 9. Advanced Fuzzy Subsequence Search (Across All Fields)" << endl;
    cout << "10. Display Total Count of Contacts" << endl;
    cout << "11. View Search History (Reverse Sorted by Date/Time)" << endl;
    cout << "12. View Top 5 Frequently Viewed Contacts" << endl;
    cout << "13. Contact Groups Management Menu" << endl;
    cout << " 0. Quit Application" << endl;
    cout << "=======================================================" << endl;
    cout << "Enter your choice: ";
}

void groups_menu(ContactsBook& book) {
    int choice = -1;
    do {
        cout << "\n-------------------------------------------------------" << endl;
        cout << "               GROUPS MANAGEMENT MENU                  " << endl;
        cout << "-------------------------------------------------------" << endl;
        cout << "1. Create New Group (FEATURE-ID-6)" << endl;
        cout << "2. Add Contact to Group (FEATURE-ID-7)" << endl;
        cout << "3. Remove Contact from Group (FEATURE-ID-8)" << endl;
        cout << "4. View Contact's Groups (FEATURE-ID-9)" << endl;
        cout << "5. Delete Group (FEATURE-ID-10)" << endl;
        cout << "6. Show All Groups and Members" << endl;
        cout << "0. Return to Main Menu" << endl;
        cout << "-------------------------------------------------------" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                book.create_group();
                break;
            case 2:
                book.add_to_Group();
                break;
            case 3:
                book.remove_from_group();
                break;
            case 4:
                book.view_contact_groups();
                break;
            case 5:
                book.delete_group();
                break;
            case 6:
                book.show_Groups();
                break;
            case 0:
                cout << "Returning to Main Menu..." << endl;
                break;
            default:
                cout << "Invalid choice! Try again." << endl;
                break;
        }
    } while (choice != 0);
}

int main() {
    cout << "=======================================================" << endl;
    cout << " Welcome to the Advanced Contact Book Application!     " << endl;
    cout << "=======================================================" << endl;

    int initial_capacity = 10;
    cout << "Enter initial capacity for ContactsBook (default 10): ";
    if (!(cin >> initial_capacity) || initial_capacity <= 0) {
        initial_capacity = 10;
        cin.clear();
        cin.ignore(1000, '\n');
    }

    ContactsBook book(initial_capacity);
    book.auto_load();
    cout << "Loaded " << book.total_contacts() << " contacts from persistent storage." << endl;

    int choice = -1;
    do {
        display_main_menu();
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input! Please enter a number." << endl;
            continue;
        }

        switch (choice) {
            case 1: {
                cout << "\nSelect Contact Type:" << endl;
                cout << "1. Standard Contact" << endl;
                cout << "2. Personal Contact (with DOB & Relationship)" << endl;
                cout << "3. Work Contact (with Company & Job Title)" << endl;
                cout << "Choice: ";
                int type_choice;
                cin >> type_choice;

                string fname, lname, mob, email, house, street, city, country;
                cout << "Enter First Name: "; cin >> fname;
                cout << "Enter Last Name: "; cin >> lname;
                cout << "Enter Mobile Number (11 digits): "; cin >> mob;
                cout << "Enter Email Address: "; cin >> email;
                cout << "--- Address Info ---" << endl;
                cout << "Enter House No.: "; cin >> house;
                cout << "Enter Street: "; cin >> street;
                cout << "Enter City: "; cin >> city;
                cout << "Enter Country: "; cin >> country;

                Address* addr = new Address(house, street, city, country);

                if (type_choice == 2) {
                    string dob, rel;
                    cout << "Enter Date of Birth (DD-MM-YYYY): "; cin >> dob;
                    cout << "Enter Relationship (e.g. Friend, Family): "; cin >> rel;
                    PersonalContact pc(0, fname, lname, mob, email, addr, dob, rel);
                    book.add_contact(pc);
                } else if (type_choice == 3) {
                    string comp, title;
                    cout << "Enter Company Name: "; cin >> comp;
                    cout << "Enter Job Title: "; cin >> title;
                    WorkContact wc(0, fname, lname, mob, email, addr, comp, title);
                    book.add_contact(wc);
                } else {
                    Contact c(0, fname, lname, mob, email, addr);
                    book.add_contact(c);
                }
                cout << "Contact added successfully!" << endl;
                break;
            }
            case 2:
                book.view_contact_details_by_menu();
                break;
            case 3:
                book.merge_duplicates();
                break;
            case 4: {
                string fname;
                cout << "Enter file name to save (e.g. contacts.txt or file.txt): ";
                cin >> fname;
                book.save_to_file(fname);
                cout << "Contacts successfully saved to " << fname << endl;
                break;
            }
            case 5: {
                string fname;
                cout << "Enter file name to load (e.g. contacts.txt or file.txt): ";
                cin >> fname;
                book.load_from_file(fname);
                cout << "Contacts successfully loaded from " << fname << endl;
                break;
            }
            case 6: {
                string sort_choice;
                cout << "Sort by 'first' name or 'last' name? ";
                cin >> sort_choice;
                book.print_contacts_sorted(sort_choice);
                break;
            }
            case 7:
                book.print_contacts_unsorted();
                break;
            case 8: {
                cout << "\nSearch By:" << endl;
                cout << "1. Name (First & Last)" << endl;
                cout << "2. Phone Number" << endl;
                cout << "3. Address" << endl;
                cout << "Choice: ";
                int s_choice;
                cin >> s_choice;

                if (s_choice == 1) {
                    string fn, ln;
                    cout << "Enter First Name: "; cin >> fn;
                    cout << "Enter Last Name: "; cin >> ln;
                    Contact* res = book.search_contact(fn, ln);
                    if (res != nullptr) res->print_details();
                    else cout << "Contact Not Found!" << endl;
                } else if (s_choice == 2) {
                    string mob;
                    cout << "Enter Mobile Number: "; cin >> mob;
                    Contact* res = book.search_contact(mob);
                    if (res != nullptr) res->print_details();
                    else cout << "Contact Not Found!" << endl;
                } else if (s_choice == 3) {
                    string h, s, c, co;
                    cout << "Enter House: "; cin >> h;
                    cout << "Enter Street: "; cin >> s;
                    cout << "Enter City: "; cin >> c;
                    cout << "Enter Country: "; cin >> co;
                    Address search_addr(h, s, c, co);
                    Contact* res = book.search_contact(search_addr);
                    if (res != nullptr) res->print_details();
                    else cout << "Contact Not Found!" << endl;
                } else {
                    cout << "Invalid Choice!" << endl;
                }
                break;
            }
            case 9: {
                string query;
                cout << "Enter search string (e.g. 'sal' or '397'): ";
                cin >> query;
                book.advance_search(query);
                break;
            }
            case 10:
                cout << "Total Contacts Stored: " << book.total_contacts() << endl;
                break;
            case 11:
                book.search_history();
                break;
            case 12:
                book.top_5_frequently_viewed();
                break;
            case 13:
                groups_menu(book);
                break;
            case 0:
                book.auto_save();
                cout << "Data saved successfully. Thank you for using Contact Book Application!" << endl;
                break;
            default:
                cout << "Invalid choice! Please enter a number between 0 and 13." << endl;
                break;
        }
    } while (choice != 0);

    return 0;
}