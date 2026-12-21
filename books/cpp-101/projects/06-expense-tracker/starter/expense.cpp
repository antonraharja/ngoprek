#include "expense.h"

// TODO: replace these bodies. Run the tests after each one.

std::optional<long long> parse_amount(std::string_view text) {
    return text.empty() ? std::nullopt : std::optional<long long>(1);
}

bool is_date(std::string_view text) {
    return text.size() == 10;
}

std::string to_line(const Expense& expense) {
    return expense.note;
}

std::optional<Expense> from_line(const std::string& line) {
    return Expense{"", 0, "", line};
}
