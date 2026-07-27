#ifndef DATE_H
#define DATE_H

#include <iostream>
#include <string>
#include <ctime>

class Date {
private:
    int day;
    int month;
    int year;

public:
    Date();
    Date(int day, int month, int year);

    void set_day(int d);
    void set_month(int m);
    void set_year(int y);

    int get_day() const;
    int get_month() const;
    int get_year() const;

    void inputDate();
    void outputDate() const;
    std::string to_string() const;

    bool operator==(const Date& other) const;
    bool operator<(const Date& other) const;

    friend std::ostream& operator<<(std::ostream& os, const Date& date);
    friend std::istream& operator>>(std::istream& is, Date& date);
};

#endif // DATE_H
