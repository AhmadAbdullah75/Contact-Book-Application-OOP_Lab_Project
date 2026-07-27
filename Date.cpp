#include "Date.h"
#include <iomanip>
#include <sstream>

Date::Date() {
    std::time_t t = std::time(nullptr);
    std::tm* now = std::localtime(&t);
    if (now != nullptr) {
        day = now->tm_mday;
        month = now->tm_mon + 1;
        year = now->tm_year + 1900;
    } else {
        day = 1;
        month = 1;
        year = 2026;
    }
}

Date::Date(int day, int month, int year) : day(day), month(month), year(year) {}

void Date::set_day(int d) { day = d; }
void Date::set_month(int m) { month = m; }
void Date::set_year(int y) { year = y; }

int Date::get_day() const { return day; }
int Date::get_month() const { return month; }
int Date::get_year() const { return year; }

void Date::inputDate() {
    std::cout << "Enter day: ";
    std::cin >> day;
    std::cout << "Enter month: ";
    std::cin >> month;
    std::cout << "Enter year: ";
    std::cin >> year;
}

void Date::outputDate() const {
    std::cout << "Date: " << to_string() << std::endl;
}

std::string Date::to_string() const {
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(2) << day << "-"
        << std::setfill('0') << std::setw(2) << month << "-"
        << year;
    return oss.str();
}

bool Date::operator==(const Date& other) const {
    return day == other.day && month == other.month && year == other.year;
}

bool Date::operator<(const Date& other) const {
    if (year != other.year) return year < other.year;
    if (month != other.month) return month < other.month;
    return day < other.day;
}

std::ostream& operator<<(std::ostream& os, const Date& date) {
    os << date.to_string();
    return os;
}

std::istream& operator>>(std::istream& is, Date& date) {
    is >> date.day >> date.month >> date.year;
    return is;
}