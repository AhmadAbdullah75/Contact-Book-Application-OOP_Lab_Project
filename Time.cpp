#include "Time.h"
#include <iomanip>
#include <sstream>

Time::Time() {
    std::time_t t = std::time(nullptr);
    std::tm* now = std::localtime(&t);
    if (now != nullptr) {
        hours = now->tm_hour;
        minutes = now->tm_min;
        seconds = now->tm_sec;
    } else {
        hours = 0;
        minutes = 0;
        seconds = 0;
    }
}

Time::Time(int hours, int minutes, int seconds) : hours(hours), minutes(minutes), seconds(seconds) {}

void Time::set_hours(int h) { hours = h; }
void Time::set_minutes(int m) { minutes = m; }
void Time::set_seconds(int s) { seconds = s; }

int Time::get_hours() const { return hours; }
int Time::get_minutes() const { return minutes; }
int Time::get_seconds() const { return seconds; }

void Time::inputTime() {
    std::cout << "Enter hours: ";
    std::cin >> hours;
    std::cout << "Enter minutes: ";
    std::cin >> minutes;
    std::cout << "Enter seconds: ";
    std::cin >> seconds;
}

void Time::outputTime() const {
    std::cout << "Time: " << to_string() << std::endl;
}

std::string Time::to_string() const {
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(2) << hours << ":"
        << std::setfill('0') << std::setw(2) << minutes << ":"
        << std::setfill('0') << std::setw(2) << seconds;
    return oss.str();
}

bool Time::operator==(const Time& other) const {
    return hours == other.hours && minutes == other.minutes && seconds == other.seconds;
}

bool Time::operator<(const Time& other) const {
    if (hours != other.hours) return hours < other.hours;
    if (minutes != other.minutes) return minutes < other.minutes;
    return seconds < other.seconds;
}

std::ostream& operator<<(std::ostream& os, const Time& time) {
    os << time.to_string();
    return os;
}

std::istream& operator>>(std::istream& is, Time& time) {
    is >> time.hours >> time.minutes >> time.seconds;
    return is;
}