// Homework 20, problem 3: Class in two files. Split the class into
// playlist.h and playlist.cpp.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o playlist main.cpp
// Run:     ./playlist

#include <iostream>
#include <string>
#include <vector>

class Playlist {
public:
    void add(const std::string& song) { songs_.push_back(song); }

    void next() {
        if (!songs_.empty()) {
            position_ = (position_ + 1) % songs_.size();
        }
    }

    std::string current() const {
        return songs_.empty() ? "(empty)" : songs_[position_];
    }

private:
    std::vector<std::string> songs_;
    std::size_t position_ = 0;
};

int main() {
    Playlist list;
    list.add("Intro");
    list.add("Main theme");
    list.next();
    std::cout << list.current() << "\n";
    return 0;
}
