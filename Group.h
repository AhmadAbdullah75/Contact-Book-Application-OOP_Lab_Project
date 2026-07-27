#ifndef GROUP_H
#define GROUP_H

#include <iostream>
#include <string>
#include "list.h"

using namespace std;

class Group {
private:
    int group_id;
    string group_name;
    List<int> contact_ids;

public:
    Group();
    Group(int group_id, string group_name);

    void set_group_id(int id);
    int get_group_id() const;

    void set_group_name(string name);
    string get_group_name() const;

    bool add_contact_id(int contact_id);
    bool remove_contact_id(int contact_id);
    bool has_contact_id(int contact_id) const;

    const List<int>& get_contact_ids() const;
    int get_contact_count() const;
};

#endif // GROUP_H
