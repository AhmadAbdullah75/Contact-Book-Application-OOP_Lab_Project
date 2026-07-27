#include "SearchHistory.h"
#include <fstream>
#include <sstream>

HistoryItem::HistoryItem() : query("") {}

HistoryItem::HistoryItem(string query, Date date, Time time)
    : query(query), date(date), time(time) {}

void HistoryItem::setQuery(string q) { query = q; }
void HistoryItem::setDate(Date d) { date = d; }
void HistoryItem::setTime(Time t) { time = t; }

string HistoryItem::getQuery() const { return query; }
Date HistoryItem::getDate() const { return date; }
Time HistoryItem::getTime() const { return time; }

void HistoryItem::show_history() const {
    cout << "Query: " << query << "\t| Time: " << time.to_string() << "\t| Date: " << date.to_string() << endl;
}

SearchHistory::SearchHistory() {}

void SearchHistory::add_search_query(string query) {
    if (query.empty()) return;
    Date d;
    Time t;
    HistoryItem item(query, d, t);
    history_list.add_item(item);
}

void SearchHistory::setSearchHistory(string s) {
    add_search_query(s);
}

string SearchHistory::getSearchHistory() const {
    if (history_list.get_size() > 0) {
        return history_list[history_list.get_size() - 1].getQuery();
    }
    return "";
}

void SearchHistory::show_history() const {
    print_history_reverse();
}

void SearchHistory::print_history_reverse() const {
    int total = history_list.get_size();
    if (total == 0) {
        cout << "Search history is empty." << endl;
        return;
    }

    cout << "=== Search History (Latest First) ===" << endl;
    for (int i = total - 1; i >= 0; i--) {
        history_list[i].show_history();
    }
}

void SearchHistory::save_to_file(string file_name) const {
    ofstream output(file_name);
    if (!output.is_open()) return;

    output << history_list.get_size() << endl;
    for (int i = 0; i < history_list.get_size(); i++) {
        const HistoryItem& item = history_list[i];
        Date d = item.getDate();
        Time t = item.getTime();
        output << item.getQuery() << ","
               << d.get_day() << "," << d.get_month() << "," << d.get_year() << ","
               << t.get_hours() << "," << t.get_minutes() << "," << t.get_seconds() << endl;
    }
    output.close();
}

void SearchHistory::load_from_file(string file_name) {
    ifstream input(file_name);
    if (!input.is_open()) return;

    int count = 0;
    if (!(input >> count)) return;
    input.ignore();

    history_list.clear();
    for (int i = 0; i < count; i++) {
        string line;
        if (getline(input, line)) {
            stringstream ss(line);
            string q;
            int d, m, y, th, tm, ts;
            char comma;
            if (getline(ss, q, ',') &&
                ss >> d >> comma >> m >> comma >> y >> comma >> th >> comma >> tm >> comma >> ts) {
                Date date(d, m, y);
                Time time(th, tm, ts);
                history_list.add_item(HistoryItem(q, date, time));
            }
        }
    }
    input.close();
}

int SearchHistory::get_count() const {
    return history_list.get_size();
}