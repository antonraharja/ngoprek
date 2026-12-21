// Chapter 23 example: a class that writes none of the special
// functions.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o rule-of-zero exercises/23/10-rule-of-zero.cpp
// Run:     ./rule-of-zero

#include <iostream>
#include <string>
#include <utility>
#include <vector>

class Playlist {
public:
    explicit Playlist(std::string name) : name_(std::move(name)) {}

    void add(std::string song) { songs_.push_back(std::move(song)); }

    void print() const {
        std::cout << name_ << ":";
        for (const std::string& song : songs_) {
            std::cout << " " << song;
        }
        std::cout << "\n";
    }

private:
    std::string name_;
    std::vector<std::string> songs_;
};

int main() {
    Playlist morning("morning");
    morning.add("Bengawan Solo");
    morning.add("Kopi Dangdut");

    Playlist copy = morning;  // copy: works, independent
    copy.add("Rayuan Pulau Kelapa");

    Playlist moved = std::move(morning);  // move: works, cheap

    copy.print();
    moved.print();
    return 0;
}
