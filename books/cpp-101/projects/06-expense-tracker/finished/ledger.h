// The list of all expenses.
#pragma once

#include "expense.h"

#include <cstddef>
#include <istream>
#include <map>
#include <ostream>
#include <string>
#include <vector>

class Ledger {
public:
    // Keeps the expenses sorted by date.
    void add(const Expense& expense);

    // Removes the expense with this number, counted from 1. False if
    // there is none.
    bool remove(std::size_t number);

    const std::vector<Expense>& expenses() const { return expenses_; }
    long long total() const;
    std::map<std::string, long long> totals_by_category() const;

    // Throws std::runtime_error, with the line number, for a bad line.
    static Ledger load(std::istream& in);
    void save(std::ostream& out) const;

private:
    std::vector<Expense> expenses_;
};
