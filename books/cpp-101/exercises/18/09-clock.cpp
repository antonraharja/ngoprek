// Chapter 18 example: a class that keeps its invariant.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o clock exercises/18/09-clock.cpp
// Run:     ./clock

#include <format>
#include <iostream>
#include <string>

class Clock {
public:
    Clock(int hours, int minutes) { set(hours * 60 + minutes); }

    void add_minutes(int minutes) { set(since_midnight_ + minutes); }

    int hours() const { return since_midnight_ / 60; }
    int minutes() const { return since_midnight_ % 60; }
    std::string text() const { return std::format("{:02}:{:02}", hours(), minutes()); }

private:
    static constexpr int minutes_per_day = 24 * 60;

    // Brings any number of minutes into the range 0 to 1439.
    void set(int total) {
        since_midnight_ = (total % minutes_per_day + minutes_per_day) % minutes_per_day;
    }

    int since_midnight_ = 0;  // always 0 to 1439
};

int main() {
    Clock alarm(6, 30);
    std::cout << "alarm      " << alarm.text() << "\n";

    alarm.add_minutes(45);
    std::cout << "+45 min    " << alarm.text() << "\n";

    alarm.add_minutes(-8 * 60);
    std::cout << "-8 hours   " << alarm.text() << "\n";

    Clock odd(25, 70);
    std::cout << "25:70 is   " << odd.text() << "\n";
    return 0;
}
