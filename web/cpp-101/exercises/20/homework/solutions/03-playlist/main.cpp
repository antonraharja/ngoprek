// Homework 20, problem 3 -- solution: Class in two files.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o playlist main.cpp playlist.cpp
// Run:     ./playlist

#include "playlist.h"

#include <iostream>

int main() {
    Playlist list;
    list.add("Intro");
    list.add("Main theme");
    list.next();
    std::cout << list.current() << "\n";
    return 0;
}
