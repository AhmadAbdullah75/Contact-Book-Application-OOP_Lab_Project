#include "ContactsBook.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>

ContactsBook::ContactsBook(int size_of_list) {
    size_of_contacts = size_of_list > 0 ? size_of_list : 10;
    contacts_list = new Contact[size_of_contacts];
    contacts_count = 0;
    next_contact_id = 1;

    // Initialize default groups
    groups_list.add_item(Group(1, "Family"));
    groups_list.add_item(Group(2, "Friends"));
    groups_list.add_item(Group(3, "Work"));
    groups_list.add_item(Group(4, "Colleagues"));
}

ContactsBook::ContactsBook(const ContactsBook& other) {
    size_of_contacts = other.size_of_contacts;
    contacts_count = other.contacts_count;
    next_contact_id = other.next_contact_id;
    contacts_list = new Contact[size_of_contacts];
    for (int i = 0; i < contacts_count; i++) {
        contacts_list[i] = other.contacts_list[i];
    }
    groups_list = other.groups_list;
    history = other.history;
}

ContactsBook& ContactsBook::operator=(const ContactsBook& other) {
    if (this != &other) {
        delete[] contacts_list;
        size_of_contacts = other.size_of_contacts;
        contacts_count = other.contacts_count;
        next_contact_id = other.next_contact_id;
        contacts_list = new Contact[size_of_contacts];
        for (int i = 0; i < contacts_count; i++) {
            contacts_list[i] = other.contacts_list[i];
        }
        groups_list = other.groups_list;
        history = other.history;
    }
    return *this;
}

ContactsBook::~ContactsBook() {
    delete[] contacts_list;
    contacts_list = nullptr;
}

bool ContactsBook::full() const {
    return contacts_count >= size_of_contacts;
}

void ContactsBook::resize_list() {
    int new_size = size_of_contacts * 2;
    Contact* new_list = new Contact[new_size];
    for (int i = 0; i < contacts_count; i++) {
        new_list[i] = contacts_list[i];
    }
    delete[] contacts_list;
    contacts_list = new_list;
    size_of_contacts = new_size;
}

void ContactsBook::add_contact(const Contact& contact) {
    if (full()) {
        resize_list();
    }
    contacts_list[contacts_count] = contact;
    if (contacts_list[contacts_count].getId() == 0) {
        contacts_list[contacts_count].setId(next_contact_id++);
    } else if (contacts_list[contacts_count].getId() >= next_contact_id) {
        next_contact_id = contacts_list[contacts_count].getId() + 1;
    }
    contacts_count++;
    auto_save();
}

int ContactsBook::total_contacts() const {
    return contacts_count;
}

Contact* ContactsBook::search_contact(string first_name, string last_name) {
    history.add_search_query(first_name + " " + last_name);
    for (int i = 0; i < contacts_count; i++) {
        if (contacts_list[i].getFirstName() == first_name &&
            contacts_list[i].getLastName() == last_name) {
            contacts_list[i].incrementViewCount();
            auto_save();
            cout << "Contact Found!" << endl;
            return &contacts_list[i];
        }
    }
    return nullptr;
}

Contact* ContactsBook::search_contact(string phone) {
    history.add_search_query(phone);
    for (int i = 0; i < contacts_count; i++) {
        if (contacts_list[i].getMobileNumber() == phone) {
            contacts_list[i].incrementViewCount();
            auto_save();
            cout << "Contact Found!" << endl;
            return &contacts_list[i];
        }
    }
    return nullptr;
}

Contact* ContactsBook::search_contact(const Address& address) {
    history.add_search_query(address.getCity() + " " + address.getCountry());
    for (int i = 0; i < contacts_count; i++) {
        if (contacts_list[i].getAddress().equals(address)) {
            contacts_list[i].incrementViewCount();
            auto_save();
            cout << "Contact Found!" << endl;
            return &contacts_list[i];
        }
    }
    return nullptr;
}

Contact* ContactsBook::new_search(string general) {
    history.add_search_query(general);
    for (int i = 0; i < contacts_count; i++) {
        if (contacts_list[i].getFirstName() == general ||
            contacts_list[i].getLastName() == general ||
            contacts_list[i].getEmail() == general ||
            contacts_list[i].getMobileNumber() == general ||
            contacts_list[i].getAddress().getHouse() == general ||
            contacts_list[i].getAddress().getStreet() == general ||
            contacts_list[i].getAddress().getCity() == general ||
            contacts_list[i].getAddress().getCountry() == general) {
            contacts_list[i].incrementViewCount();
            auto_save();
            return &contacts_list[i];
        }
    }
    return nullptr;
}

bool ContactsBook::matches_subsequence(const string& text, const string& query) const {
    if (query.empty()) return true;
    size_t t_idx = 0;
    size_t q_idx = 0;
    while (t_idx < text.length() && q_idx < query.length()) {
        if (std::tolower(static_cast<unsigned char>(text[t_idx])) ==
            std::tolower(static_cast<unsigned char>(query[q_idx]))) {
            q_idx++;
        }
        t_idx++;
    }
    return q_idx == query.length();
}

void ContactsBook::advance_search(string query) {
    if (query.empty()) {
        cout << "Enter search string: ";
        cin >> query;
    }
    history.add_search_query(query);

    int found_count = 0;
    cout << "\n================ Search Results for '" << query << "' ================" << endl;
    for (int i = 0; i < contacts_count; i++) {
        const Contact& c = contacts_list[i];
        Address addr = c.getAddress();
        bool match = matches_subsequence(c.getFirstName(), query) ||
                     matches_subsequence(c.getLastName(), query) ||
                     matches_subsequence(c.getMobileNumber(), query) ||
                     matches_subsequence(c.getEmail(), query) ||
                     matches_subsequence(c.getGroup(), query) ||
                     matches_subsequence(addr.getHouse(), query) ||
                     matches_subsequence(addr.getStreet(), query) ||
                     matches_subsequence(addr.getCity(), query) ||
                     matches_subsequence(addr.getCountry(), query);

        if (match) {
            contacts_list[i].incrementViewCount();
            contacts_list[i].print_details();
            found_count++;
        }
    }
    auto_save();
    cout << "Total Contacts Found: " << found_count << endl;
    cout << "================================================================" << endl;
}

void ContactsBook::sort_contacts_list(Contact* list, int count, string choice) const {
    if (choice == "first" || choice == "First") {
        for (int i = 0; i < count - 1; i++) {
            for (int j = i + 1; j < count; j++) {
                if (list[i].getFirstName() > list[j].getFirstName()) {
                    Contact temp = list[i];
                    list[i] = list[j];
                    list[j] = temp;
                }
            }
        }
    } else if (choice == "last" || choice == "Last") {
        for (int i = 0; i < count - 1; i++) {
            for (int j = i + 1; j < count; j++) {
                if (list[i].getLastName() > list[j].getLastName()) {
                    Contact temp = list[i];
                    list[i] = list[j];
                    list[j] = temp;
                }
            }
        }
    }
}

void ContactsBook::print_contacts_sorted(string choice) {
    if (contacts_count == 0) {
        cout << "No contacts stored in the book." << endl;
        return;
    }
    sort_contacts_list(contacts_list, contacts_count, choice);
    print_contacts_unsorted();
}

void ContactsBook::print_contacts_unsorted() const {
    if (contacts_count == 0) {
        cout << "No contacts stored in the book." << endl;
        return;
    }
    cout << "\n-------------------------------------------------------------------------------" << endl;
    cout << "ID\tFirst Name\tLast Name\tMobile Number\tEmail\t\tGroup" << endl;
    cout << "-------------------------------------------------------------------------------" << endl;
    for (int i = 0; i < contacts_count; i++) {
        cout << contacts_list[i].getId() << "\t"
             << contacts_list[i].getFirstName() << "\t\t"
             << contacts_list[i].getLastName() << "\t\t"
             << contacts_list[i].getMobileNumber() << "\t"
             << contacts_list[i].getEmail() << "\t"
             << contacts_list[i].getGroup() << endl;
    }
    cout << "-------------------------------------------------------------------------------" << endl;
}

void ContactsBook::view_contact_details_by_menu() {
    if (contacts_count == 0) {
        cout << "No contacts available." << endl;
        return;
    }
    print_contacts_unsorted();
    cout << "Enter Contact ID to view details: ";
    int id;
    cin >> id;

    int index = -1;
    for (int i = 0; i < contacts_count; i++) {
        if (contacts_list[i].getId() == id) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        cout << "Contact with ID " << id << " not found!" << endl;
        return;
    }

    contacts_list[index].incrementViewCount();
    auto_save();
    contacts_list[index].print_details();

    cout << "\nOptions for this contact:" << endl;
    cout << "1. Update Details (FEATURE-ID-2)" << endl;
    cout << "2. Delete Contact (FEATURE-ID-3)" << endl;
    cout << "0. Back to Main Menu" << endl;
    cout << "Choice: ";
    int sub_choice;
    cin >> sub_choice;

    if (sub_choice == 1) {
        string fname, lname, mob, em, house, street, city, country;
        cout << "Enter New First Name: "; cin >> fname;
        cout << "Enter New Last Name: "; cin >> lname;
        cout << "Enter New Mobile Number: "; cin >> mob;
        cout << "Enter New Email: "; cin >> em;
        cout << "Enter House: "; cin >> house;
        cout << "Enter Street: "; cin >> street;
        cout << "Enter City: "; cin >> city;
        cout << "Enter Country: "; cin >> country;

        contacts_list[index].setFirstName(fname);
        contacts_list[index].setLastName(lname);
        contacts_list[index].setMobileNumber(mob);
        contacts_list[index].setEmail(em);
        Address* new_addr = new Address(house, street, city, country);
        contacts_list[index].setAddress(new_addr);
        auto_save();
        cout << "Contact updated successfully!" << endl;
    } else if (sub_choice == 2) {
        int del_id = contacts_list[index].getId();
        remove_contact_from_all_groups(del_id);
        for (int i = index; i < contacts_count - 1; i++) {
            contacts_list[i] = contacts_list[i + 1];
        }
        contacts_count--;
        auto_save();
        cout << "Contact deleted successfully!" << endl;
    }
}

void ContactsBook::update_contact_info() {
    string name;
    cout << "Enter First Name of Contact to Update: ";
    cin >> name;
    for (int i = 0; i < contacts_count; i++) {
        if (contacts_list[i].getFirstName() == name) {
            string fname, lname, mob, em, house, street, city, country;
            cout << "Enter New First Name: "; cin >> fname;
            cout << "Enter New Last Name: "; cin >> lname;
            cout << "Enter New Mobile: "; cin >> mob;
            cout << "Enter New Email: "; cin >> em;
            cout << "Enter House: "; cin >> house;
            cout << "Enter Street: "; cin >> street;
            cout << "Enter City: "; cin >> city;
            cout << "Enter Country: "; cin >> country;

            contacts_list[i].setFirstName(fname);
            contacts_list[i].setLastName(lname);
            contacts_list[i].setMobileNumber(mob);
            contacts_list[i].setEmail(em);
            Address* new_addr = new Address(house, street, city, country);
            contacts_list[i].setAddress(new_addr);
            auto_save();
            cout << "Contact Updated Successfully!" << endl;
            return;
        }
    }
    cout << "Contact Not Found!" << endl;
}

void ContactsBook::remove_contact_from_all_groups(int contact_id) {
    for (int i = 0; i < groups_list.get_size(); i++) {
        groups_list[i].remove_contact_id(contact_id);
    }
}

void ContactsBook::delete_contact() {
    string name;
    cout << "Enter First Name of Contact to Delete: ";
    cin >> name;
    for (int i = 0; i < contacts_count; i++) {
        if (contacts_list[i].getFirstName() == name) {
            int del_id = contacts_list[i].getId();
            remove_contact_from_all_groups(del_id);
            for (int j = i; j < contacts_count - 1; j++) {
                contacts_list[j] = contacts_list[j + 1];
            }
            contacts_count--;
            auto_save();
            cout << "Contact Deleted Successfully!" << endl;
            return;
        }
    }
    cout << "Contact Not Found!" << endl;
}

void ContactsBook::merge_duplicates() {
    int merged_count = 0;
    for (int i = 0; i < contacts_count; i++) {
        for (int j = i + 1; j < contacts_count;) {
            if (contacts_list[i].equals(contacts_list[j])) {
                int dup_id = contacts_list[j].getId();
                remove_contact_from_all_groups(dup_id);
                for (int k = j; k < contacts_count - 1; k++) {
                    contacts_list[k] = contacts_list[k + 1];
                }
                contacts_count--;
                merged_count++;
            } else {
                j++;
            }
        }
    }
    auto_save();
    cout << "Merged " << merged_count << " duplicate contacts!" << endl;
}

void ContactsBook::search_history() const {
    history.show_history();
}

void ContactsBook::top_5_frequently_viewed() const {
    if (contacts_count == 0) {
        cout << "No contacts in book." << endl;
        return;
    }

    Contact* copy_arr = new Contact[contacts_count];
    for (int i = 0; i < contacts_count; i++) {
        copy_arr[i] = contacts_list[i];
    }

    for (int i = 0; i < contacts_count - 1; i++) {
        for (int j = i + 1; j < contacts_count; j++) {
            if (copy_arr[i].getViewCount() < copy_arr[j].getViewCount()) {
                Contact temp = copy_arr[i];
                copy_arr[i] = copy_arr[j];
                copy_arr[j] = temp;
            }
        }
    }

    cout << "\n=== Top 5 Frequently Viewed Contacts ===" << endl;
    int limit = contacts_count < 5 ? contacts_count : 5;
    for (int i = 0; i < limit; i++) {
        if (copy_arr[i].getViewCount() > 0) {
            cout << i + 1 << ". " << copy_arr[i].getFirstName() << " " << copy_arr[i].getLastName()
                 << " (Viewed " << copy_arr[i].getViewCount() << " times)" << endl;
        } else {
            cout << i + 1 << ". " << copy_arr[i].getFirstName() << " " << copy_arr[i].getLastName()
                 << " (Not viewed yet)" << endl;
        }
    }
    delete[] copy_arr;
}

void ContactsBook::create_group(string name) {
    if (name.empty()) {
        cout << "Enter New Group Name: ";
        cin >> name;
    }
    int new_g_id = groups_list.get_size() + 1;
    groups_list.add_item(Group(new_g_id, name));
    auto_save();
    cout << "Group '" << name << "' created successfully!" << endl;
}

void ContactsBook::add_to_Group() {
    if (groups_list.get_size() == 0) {
        cout << "No groups available. Create a group first!" << endl;
        return;
    }

    cout << "\n--- Available Groups ---" << endl;
    for (int i = 0; i < groups_list.get_size(); i++) {
        cout << i + 1 << ". " << groups_list[i].get_group_name() << endl;
    }
    cout << "Choose Group (1 - " << groups_list.get_size() << "): ";
    int g_choice;
    cin >> g_choice;
    if (g_choice < 1 || g_choice > groups_list.get_size()) {
        cout << "Invalid Group Choice!" << endl;
        return;
    }

    print_contacts_unsorted();
    cout << "Enter Contact ID to add to group: ";
    int c_id;
    cin >> c_id;

    bool found = false;
    for (int i = 0; i < contacts_count; i++) {
        if (contacts_list[i].getId() == c_id) {
            found = true;
            groups_list[g_choice - 1].add_contact_id(c_id);
            contacts_list[i].setGroup(groups_list[g_choice - 1].get_group_name());
            cout << "Contact '" << contacts_list[i].getFirstName() << "' added to group '"
                 << groups_list[g_choice - 1].get_group_name() << "' successfully!" << endl;
            break;
        }
    }
    if (!found) {
        cout << "Contact ID not found!" << endl;
    } else {
        auto_save();
    }
}

void ContactsBook::remove_from_group() {
    if (groups_list.get_size() == 0) {
        cout << "No groups available." << endl;
        return;
    }

    show_Groups();
    cout << "Select Group Number to remove contact from: ";
    int g_idx;
    cin >> g_idx;
    if (g_idx < 1 || g_idx > groups_list.get_size()) {
        cout << "Invalid Group!" << endl;
        return;
    }

    cout << "Enter Contact ID to remove from this group: ";
    int c_id;
    cin >> c_id;

    if (groups_list[g_idx - 1].remove_contact_id(c_id)) {
        for (int i = 0; i < contacts_count; i++) {
            if (contacts_list[i].getId() == c_id && contacts_list[i].getGroup() == groups_list[g_idx - 1].get_group_name()) {
                contacts_list[i].setGroup("No Group");
            }
        }
        auto_save();
        cout << "Contact removed from group successfully!" << endl;
    } else {
        cout << "Contact ID not found in this group!" << endl;
    }
}

void ContactsBook::view_contact_groups() {
    print_contacts_unsorted();
    cout << "Enter Contact ID to view its groups: ";
    int c_id;
    cin >> c_id;

    cout << "\nGroups for Contact ID " << c_id << ":" << endl;
    int count = 0;
    for (int i = 0; i < groups_list.get_size(); i++) {
        if (groups_list[i].has_contact_id(c_id)) {
            cout << "- " << groups_list[i].get_group_name() << endl;
            count++;
        }
    }
    if (count == 0) {
        cout << "Contact belongs to no custom groups." << endl;
    }
}

void ContactsBook::delete_group() {
    if (groups_list.get_size() == 0) {
        cout << "No groups to delete." << endl;
        return;
    }

    cout << "\n--- Available Groups ---" << endl;
    for (int i = 0; i < groups_list.get_size(); i++) {
        cout << i + 1 << ". " << groups_list[i].get_group_name() << endl;
    }
    cout << "Select Group Number to delete: ";
    int g_idx;
    cin >> g_idx;

    if (g_idx < 1 || g_idx > groups_list.get_size()) {
        cout << "Invalid Group Number!" << endl;
        return;
    }

    string deleted_group_name = groups_list[g_idx - 1].get_group_name();
    groups_list.remove_at(g_idx - 1);

    for (int i = 0; i < contacts_count; i++) {
        if (contacts_list[i].getGroup() == deleted_group_name) {
            contacts_list[i].setGroup("No Group");
        }
    }

    auto_save();
    cout << "Group '" << deleted_group_name << "' deleted successfully!" << endl;
}

void ContactsBook::show_Groups() const {
    if (groups_list.get_size() == 0) {
        cout << "No groups available." << endl;
        return;
    }

    cout << "\n=============== GROUPS LIST ===============" << endl;
    for (int i = 0; i < groups_list.get_size(); i++) {
        const Group& g = groups_list[i];
        cout << "\nGroup #" << i + 1 << ": " << g.get_group_name() << " (ID: " << g.get_group_id() << ")" << endl;
        const List<int>& ids = g.get_contact_ids();
        if (ids.get_size() == 0) {
            cout << "  (No contacts in this group)" << endl;
        } else {
            for (int j = 0; j < ids.get_size(); j++) {
                int c_id = ids[j];
                for (int k = 0; k < contacts_count; k++) {
                    if (contacts_list[k].getId() == c_id) {
                        cout << "  - [" << c_id << "] " << contacts_list[k].getFirstName() << " "
                             << contacts_list[k].getLastName() << " (" << contacts_list[k].getMobileNumber() << ")" << endl;
                    }
                }
            }
        }
    }
    cout << "===========================================" << endl;
}

void ContactsBook::save_to_file(string file_name) {
    ofstream output(file_name);
    if (!output.is_open()) {
        cout << "Error opening file " << file_name << endl;
        return;
    }

    output << contacts_count << endl;
    for (int i = 0; i < contacts_count; i++) {
        const Contact& c = contacts_list[i];
        Address addr = c.getAddress();
        output << c.getId() << ","
               << c.getFirstName() << ","
               << c.getLastName() << ","
               << c.getMobileNumber() << ","
               << c.getEmail() << ","
               << c.getGroup() << ","
               << c.getViewCount() << endl;
        output << addr.getHouse() << ","
               << addr.getStreet() << ","
               << addr.getCity() << ","
               << addr.getCountry() << endl;
    }
    output.close();

    history.save_to_file("history.txt");

    ofstream g_out("groups.txt");
    if (g_out.is_open()) {
        g_out << groups_list.get_size() << endl;
        for (int i = 0; i < groups_list.get_size(); i++) {
            const Group& g = groups_list[i];
            g_out << g.get_group_id() << "," << g.get_group_name() << endl;
            const List<int>& ids = g.get_contact_ids();
            g_out << ids.get_size();
            for (int j = 0; j < ids.get_size(); j++) {
                g_out << "," << ids[j];
            }
            g_out << endl;
        }
        g_out.close();
    }
}

void ContactsBook::load_from_file(string file_name) {
    ifstream input(file_name);
    if (!input.is_open()) {
        return;
    }

    int count = 0;
    if (!(input >> count)) return;
    input.ignore();

    contacts_count = 0;
    for (int i = 0; i < count; i++) {
        string line1, line2;
        if (getline(input, line1) && getline(input, line2)) {
            stringstream ss1(line1);
            stringstream ss2(line2);

            int id, view_count;
            string fname, lname, mob, em, grp;
            string house, street, city, country;

            string id_str, view_str;
            getline(ss1, id_str, ',');
            getline(ss1, fname, ',');
            getline(ss1, lname, ',');
            getline(ss1, mob, ',');
            getline(ss1, em, ',');
            getline(ss1, grp, ',');
            getline(ss1, view_str);

            getline(ss2, house, ',');
            getline(ss2, street, ',');
            getline(ss2, city, ',');
            getline(ss2, country);

            id = id_str.empty() ? 0 : stoi(id_str);
            view_count = view_str.empty() ? 0 : stoi(view_str);

            Address* addr = new Address(house, street, city, country);
            Contact c(id, fname, lname, mob, em, addr);
            c.setGroup(grp);
            c.setViewCount(view_count);

            add_contact(c);
        }
    }
    input.close();

    history.load_from_file("history.txt");

    ifstream g_in("groups.txt");
    if (g_in.is_open()) {
        int g_count = 0;
        if (g_in >> g_count) {
            g_in.ignore();
            groups_list.clear();
            for (int i = 0; i < g_count; i++) {
                string g_line1, g_line2;
                if (getline(g_in, g_line1) && getline(g_in, g_line2)) {
                    stringstream ss_g1(g_line1);
                    string g_id_str, g_name;
                    getline(ss_g1, g_id_str, ',');
                    getline(ss_g1, g_name);

                    int g_id = g_id_str.empty() ? 0 : stoi(g_id_str);
                    Group grp_obj(g_id, g_name);

                    stringstream ss_g2(g_line2);
                    string ids_count_str;
                    getline(ss_g2, ids_count_str, ',');
                    int ids_count = ids_count_str.empty() ? 0 : stoi(ids_count_str);
                    for (int j = 0; j < ids_count; j++) {
                        string cid_str;
                        if (j == ids_count - 1) {
                            getline(ss_g2, cid_str);
                        } else {
                            getline(ss_g2, cid_str, ',');
                        }
                        if (!cid_str.empty()) {
                            grp_obj.add_contact_id(stoi(cid_str));
                        }
                    }
                    groups_list.add_item(grp_obj);
                }
            }
        }
        g_in.close();
    }
}

void ContactsBook::auto_save() {
    save_to_file("contacts.txt");
}

void ContactsBook::auto_load() {
    load_from_file("contacts.txt");
}

Contact* ContactsBook::get_contacts_array() const {
    return contacts_list;
}

int ContactsBook::get_contacts_count() const {
    return contacts_count;
}