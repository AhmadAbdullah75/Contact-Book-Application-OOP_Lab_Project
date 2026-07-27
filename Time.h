#ifndef TIME_H
#define TIME_H

#include <iostream>
#include <string>
#include <ctime>

class Time {
private:
    int hours;
    int minutes;
    int seconds;

public:
    Time();
    Time(int hours, int minutes, int seconds);

    void set_hours(int h);
    void set_minutes(int m);
    void set_seconds(int s);

    int get_hours() const;
    int get_minutes() const;
    int get_seconds() const;

    void inputTime();
    void outputTime() const;
    std::string to_string() const;

    bool operator==(const Time& other) const;
    bool operator<(const Time& other) const;

    friend std::ostream& operator<<(std::ostream& os, const Time& time);
    friend std::istream& operator>>(std::istream& is, Time& time);
};

#endif // TIME_H
