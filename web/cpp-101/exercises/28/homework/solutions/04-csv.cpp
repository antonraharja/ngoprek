// Homework 28, problem 4 -- solution: CSV report.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o csv exercises/28/homework/solutions/04-csv.cpp
// Run:     ./csv exercises/28/homework/sales.csv

#include <charconv>
#include <format>
#include <fstream>
#include <iostream>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <string_view>

std::optional<int> parse_int(std::string_view text) {
    int value = 0;
    const char* end = text.data() + text.size();
    auto [stopped, error] = std::from_chars(text.data(), end, value);
    if (error != std::errc{} || stopped != end) {
        return std::nullopt;
    }
    return value;
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "usage: " << argv[0] << " FILE\n";
        return 1;
    }
    const std::string path = argv[1];
    std::ifstream file(path);
    if (!file) {
        std::cerr << argv[0] << ": cannot open " << path << "\n";
        return 1;
    }

    std::map<std::string, long long> totals;
    std::string line;
    std::getline(file, line);  // skip the header
    for (int number = 2; std::getline(file, line); ++number) {
        std::istringstream in(line);
        std::string product;
        std::string quantity_text;
        std::string price_text;
        std::getline(in, product, ',');
        std::getline(in, quantity_text, ',');
        std::getline(in, price_text);

        auto quantity = parse_int(quantity_text);
        auto price = parse_int(price_text);
        if (product.empty() || !quantity || !price) {
            std::cerr << path << ":" << number << ": skipped: " << line << "\n";
            continue;
        }
        totals[product] += static_cast<long long>(*quantity) * *price;
    }

    for (const auto& [product, total] : totals) {
        std::cout << std::format("{:<10}{:>10}\n", product, total);
    }
    return 0;
}
