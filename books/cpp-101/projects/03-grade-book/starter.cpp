// Part 4 mini-project: Grade Book (starter).
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o grade-book projects/03-grade-book/starter.cpp
// Run:     ./grade-book

#include <iostream>
#include <map>
#include <string>
#include <vector>

using GradeBook = std::map<std::string, std::vector<double>>;

void add_score(GradeBook& book, const std::string& name, double score) {
    // TODO: add the score to the student's list.
    std::cout << "TODO: add " << score << " for " << name << " (" << book.size() << " students)\n";
}

int main() {
    GradeBook book;
    std::string command;

    std::cout << "Commands: add NAME SCORE, list, top, quit\n";
    while (std::cout << "> " && std::cin >> command) {
        if (command == "quit") {
            break;
        } else if (command == "add") {
            std::string name;
            double score = 0;
            std::cin >> name >> score;
            add_score(book, name, score);
        } else {
            std::cout << "Unknown command: " << command << "\n";
        }
        // TODO: list and top, and a check for invalid scores.
    }
    return 0;
}
