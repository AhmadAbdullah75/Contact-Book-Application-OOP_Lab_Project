#ifndef CONTACTS_BOOK_H
#define CONTACTS_BOOK_H

#include <iostream>
#include <string>
#include "Address.h"
#include "Contact.h"
#include "Group.h"
#include "SearchHistory.h"
#include "list.h"

using namespace std;

class ContactsBook {
private:
    Contact* contacts_list;
    int size_of_contacts;
    int contacts_count;
    int next_contact_id;

    List<Group> groups_list;
    SearchHistory history;

    bool full() const;
    void resize_list();
    void sort_contacts_list(Contact* list, int count, string choice) const;
    bool matches_subsequence(const string& text, const string& query) const;
    void remove_contact_from_all_groups(int contact_id);

public:
    ContactsBook(int size_of_list = 10);

    // Rule of Three
    ContactsBook(const ContactsBook& other);
    ContactsBook& operator=(const ContactsBook& other);
    ~ContactsBook();

    // Contact Management
    void add_contact(const Contact& contact);
    int total_contacts() const;

    // Search Functions
    Contact* search_contact(string first_name, string last_name);
    Contact* search_contact(string phone);
    Contact* search_contact(const Address& address);
    Contact* new_search(string general);
    void advance_search(string query = "");

    // Display / Sort
    void print_contacts_sorted(string choice);
    void print_contacts_unsorted() const;

    // Mini Project & Feature 1 - 3: View, Update, Delete
    void view_contact_details_by_menu();
    void update_contact_info();
    void delete_contact();
    void merge_duplicates();

    // Feature 4 & 5: Search History & Frequently Viewed
    void search_history() const;
    void top_5_frequently_viewed() const;

    // Feature 6 - 10: Groups Management
    void create_group(string name = "");
    void add_to_Group();
    void remove_from_group();
    void view_contact_groups();
    void delete_group();
    void show_Groups() const;

    // Persistence
    void load_from_file(string file_name = "contacts.txt");
    void save_to_file(string file_name = "contacts.txt");
    void auto_save();
    void auto_load();

    // Utility Getters
    Contact* get_contacts_array() const;
    int get_contacts_count() const;
};

#endif // CONTACTS_BOOK_H