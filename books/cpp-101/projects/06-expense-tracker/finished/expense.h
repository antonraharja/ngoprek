// One expense, and how it is written in the data file.
#pragma once

#include <optional>
#include <string>
#include <string_view>

struct Expense {
    std::string date;      // YYYY-MM-DD
    long long amount = 0;  // in rupiah, above 0
    std::string category;  // one word
    std::string note;

    bool operator==(const Expense&) const = default;
};

// The number in text, or nothing if text is not a whole number above 0.
std::optional<long long> parse_amount(std::string_view text);

// True for a date such as 2026-03-09 that really exists.
bool is_date(std::string_view text);

// "2026-03-09|25000|food|lunch" and back. from_line gives nothing if
// the line is not valid.
std::string to_line(const Expense& expense);
std::optional<Expense> from_line(const std::string& line);
