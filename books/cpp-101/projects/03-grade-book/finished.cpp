// Part 4 mini-project: Grade Book (finished version).
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o grade-book projects/03-grade-book/finished.cpp
// Run:     ./grade-book

#include <algorithm>
#include <format>
#include <iostream>
#include <limits>
#include <map>
#include <numeric>
#include <ranges>
#include <string>
#include <utility>
#include <vector>

using GradeBook = std::map<std::string, std::vector<double>>;

double average(const std::vector<double>& scores) {
    if (scores.empty()) {
        return 0;
    }
    return std::accumulate(scores.begin(), scores.end(), 0.0) / static_cast<double>(scores.size());
}

void skip_line() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void add_score(GradeBook& book) {
    std::string name;
    double score = 0;
    if (!(std::cin >> name >> score)) {
        skip_line();
        std::cout << "Usage: add NAME SCORE\n";
        return;
    }
    if (score < 0 || score > 100) {
        std::cout << "A score goes from 0 to 100.\n";
        return;
    }
    book[name].push_back(score);
}

void list_students(const GradeBook& book) {
    std::cout << std::format("{:<12}{:>7}{:>9}{:>7}\n", "Name", "Scores", "Average", "Best");
    for (const auto& [name, scores] : book) {
        std::cout << std::format("{:<12}{:>7}{:>9.1f}{:>7.1f}\n", name, scores.size(),
                                 average(scores), std::ranges::max(scores));
    }
}

void print_top(const GradeBook& book, int count) {
    std::vector<std::pair<std::string, double>> ranking;
    for (const auto& [name, scores] : book) {
        ranking.push_back({name, average(scores)});
    }
    std::ranges::stable_sort(ranking, [](const auto& a, const auto& b) { return a.second > b.second; });

    int place = 1;
    for (const auto& [name, value] : ranking | std::views::take(count)) {
        std::cout << std::format("{}. {} ({:.1f})\n", place, name, value);
        ++place;
    }
}

int main() {
    GradeBook book;
    std::string command;

    std::cout << "Commands: add NAME SCORE, list, top, quit\n";
    while (std::cout << "> " && std::cin >> command) {
        if (command == "quit") {
            break;
        } else if (command == "add") {
            add_score(book);
        } else if (command == "list") {
            list_students(book);
        } else if (command == "top") {
            print_top(book, 3);
        } else {
            std::cout << "Unknown command: " << command << "\n";
            skip_line();
        }
    }
    return 0;
}
