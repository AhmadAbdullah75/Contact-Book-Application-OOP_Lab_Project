#ifndef SEARCH_HISTORY_H
#define SEARCH_HISTORY_H

#include <iostream>
#include <string>
#include "Date.h"
#include "Time.h"
#include "list.h"

using namespace std;

class HistoryItem {
private:
    string query;
    Date date;
    Time time;

public:
    HistoryItem();
    HistoryItem(string query, Date date, Time time);

    void setQuery(string q);
    void setDate(Date d);
    void setTime(Time t);

    string getQuery() const;
    Date getDate() const;
    Time getTime() const;

    void show_history() const;
};

class SearchHistory {
private:
    List<HistoryItem> history_list;

public:
    SearchHistory();

    void add_search_query(string query);
    void setSearchHistory(string s); // Legacy compatibility
    string getSearchHistory() const;

    void show_history() const;
    void print_history_reverse() const;

    void save_to_file(string file_name) const;
    void load_from_file(string file_name);

    int get_count() const;
};

#endif // SEARCH_HISTORY_H
