// Chapter 13 example: a reference is another name for a variable.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o alias exercises/13/03-alias.cpp
// Run:     ./alias

#include <iostream>

int main() {
    int score = 10;
    int& same = score;
    int copy = score;

    same += 5;
    copy += 100;

    std::cout << "score " << score << ", same " << same << ", copy " << copy << "\n";
    return 0;
}
