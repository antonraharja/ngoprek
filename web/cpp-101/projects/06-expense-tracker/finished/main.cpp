// Final project: Expense Tracker (finished version).
//
// Build: cmake -S . -B build && cmake --build build
// Run:   ./build/expenses

#include "ledger.h"

#include <charconv>
#include <cstddef>
#include <filesystem>
#include <format>
#include <fstream>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

const std::string data_path = "expenses.txt";

const std::string usage =
    "usage: expenses COMMAND\n"
    "  add DATE AMOUNT CATEGORY [NOTE]   add an expense, date as YYYY-MM-DD\n"
    "  list                              show every expense with its number\n"
    "  summary                           show the total of each category\n"
    "  remove NUMBER                     remove an expense\n";

Ledger load_file() {
    if (!std::filesystem::exists(data_path)) {
        return {};
    }
    std::ifstream file(data_path);
    if (!file) {
        throw std::runtime_error("cannot open " + data_path);
    }
    return Ledger::load(file);
}

void save_file(const Ledger& ledger) {
    std::ofstream file(data_path);
    ledger.save(file);
    file.close();
    if (!file) {
        throw std::runtime_error("cannot write " + data_path);
    }
}

void add(const std::vector<std::string>& arguments) {
    if (arguments.size() < 4 || arguments.size() > 5) {
        throw std::runtime_error("add needs DATE AMOUNT CATEGORY [NOTE]");
    }
    if (!is_date(arguments[1])) {
        throw std::runtime_error("not a date: " + arguments[1]);
    }
    auto amount = parse_amount(arguments[2]);
    if (!amount) {
        throw std::runtime_error("not an amount: " + arguments[2]);
    }
    Expense expense{arguments[1], *amount, arguments[3], ""};
    if (arguments.size() == 5) {
        expense.note = arguments[4];
    }
    if (from_line(to_line(expense)) != expense) {
        throw std::runtime_error("the category must not be empty or contain | or a line break, "
                                 "and the note must not contain a line break");
    }

    Ledger ledger = load_file();
    ledger.add(expense);
    save_file(ledger);
}

void list() {
    const Ledger ledger = load_file();
    int number = 1;
    for (const Expense& expense : ledger.expenses()) {
        std::cout << std::format("{:>3}  {}  {:>10}  {:<10}  {}\n", number, expense.date,
                                 expense.amount, expense.category, expense.note);
        ++number;
    }
}

void summary() {
    const Ledger ledger = load_file();
    for (const auto& [category, total] : ledger.totals_by_category()) {
        std::cout << std::format("{:<12}{:>10}\n", category, total);
    }
    std::cout << std::format("{:<12}{:>10}\n", "total", ledger.total());
}

// The number of an expense as list shows it: a whole number above 0.
std::optional<std::size_t> parse_position(std::string_view text) {
    std::size_t value = 0;
    const char* end = text.data() + text.size();
    auto [stopped, error] = std::from_chars(text.data(), end, value);
    if (error != std::errc{} || stopped != end || value == 0) {
        return std::nullopt;
    }
    return value;
}

void remove(const std::vector<std::string>& arguments) {
    auto number = arguments.size() == 2 ? parse_position(arguments[1]) : std::nullopt;
    if (!number) {
        throw std::runtime_error("remove needs the number of an expense");
    }
    Ledger ledger = load_file();
    if (!ledger.remove(*number)) {
        throw std::runtime_error("there is no expense " + arguments[1]);
    }
    save_file(ledger);
}

int main(int argc, char* argv[]) {
    const std::vector<std::string> arguments(argv + 1, argv + argc);
    const std::string command = arguments.empty() ? "" : arguments[0];
    try {
        if (command == "add") {
            add(arguments);
        } else if (command == "list") {
            list();
        } else if (command == "summary") {
            summary();
        } else if (command == "remove") {
            remove(arguments);
        } else {
            std::cerr << usage;
            return 1;
        }
    } catch (const std::exception& error) {
        std::cerr << "expenses: " << error.what() << "\n";
        return 1;
    }
    return 0;
}
