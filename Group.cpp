#include "Group.h"

Group::Group() : group_id(0), group_name("") {}

Group::Group(int group_id, string group_name) : group_id(group_id), group_name(group_name) {}

void Group::set_group_id(int id) { group_id = id; }
int Group::get_group_id() const { return group_id; }

void Group::set_group_name(string name) { group_name = name; }
string Group::get_group_name() const { return group_name; }

bool Group::add_contact_id(int contact_id) {
    if (!has_contact_id(contact_id)) {
        contact_ids.add_item(contact_id);
        return true;
    }
    return false;
}

bool Group::remove_contact_id(int contact_id) {
    return contact_ids.remove_item(contact_id);
}

bool Group::has_contact_id(int contact_id) const {
    return contact_ids.contains(contact_id);
}

const List<int>& Group::get_contact_ids() const {
    return contact_ids;
}

int Group::get_contact_count() const {
    return contact_ids.get_size();
}
