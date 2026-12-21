// Homework 18, problem 3 -- solution: Playlist.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o playlist exercises/18/homework/solutions/03-playlist.cpp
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
    std::cout << list.current() << "\n";
    list.add("Intro");
    list.add("Main theme");
    for (int i = 0; i < 3; ++i) {
        std::cout << list.current() << "\n";
        list.next();
    }
    return 0;
}
