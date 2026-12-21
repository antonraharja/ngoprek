#include "ledger.h"

#include <algorithm>
#include <format>
#include <stdexcept>

void Ledger::add(const Expense& expense) {
    expenses_.push_back(expense);
    std::ranges::stable_sort(expenses_, {}, &Expense::date);
}

bool Ledger::remove(std::size_t number) {
    if (number < 1 || number > expenses_.size()) {
        return false;
    }
    expenses_.erase(expenses_.begin() + static_cast<std::ptrdiff_t>(number - 1));
    return true;
}

long long Ledger::total() const {
    long long sum = 0;
    for (const Expense& expense : expenses_) {
        sum += expense.amount;
    }
    return sum;
}

std::map<std::string, long long> Ledger::totals_by_category() const {
    std::map<std::string, long long> totals;
    for (const Expense& expense : expenses_) {
        totals[expense.category] += expense.amount;
    }
    return totals;
}

Ledger Ledger::load(std::istream& in) {
    Ledger ledger;
    std::string line;
    for (int number = 1; std::getline(in, line); ++number) {
        if (line.empty()) {
            continue;
        }
        auto expense = from_line(line);
        if (!expense) {
            throw std::runtime_error(std::format("line {} is not a valid expense", number));
        }
        ledger.add(*expense);
    }
    return ledger;
}

void Ledger::save(std::ostream& out) const {
    for (const Expense& expense : expenses_) {
        out << to_line(expense) << "\n";
    }
}
