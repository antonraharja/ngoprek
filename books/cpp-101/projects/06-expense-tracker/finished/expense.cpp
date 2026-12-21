#include "expense.h"

#include <charconv>
#include <chrono>
#include <format>
#include <sstream>

// An unnamed namespace: what is inside can only be used in this file.
namespace {

// Reads a whole text as a number. Called as parse_number<int>(text),
// because T cannot be deduced from the text.
template <typename T>
std::optional<T> parse_number(std::string_view text) {
    T value = 0;
    const char* end = text.data() + text.size();
    auto [stopped, error] = std::from_chars(text.data(), end, value);
    if (error != std::errc{} || stopped != end) {
        return std::nullopt;
    }
    return value;
}

}  // namespace

std::optional<long long> parse_amount(std::string_view text) {
    auto amount = parse_number<long long>(text);
    if (!amount || *amount <= 0) {
        return std::nullopt;
    }
    return amount;
}

bool is_date(std::string_view text) {
    if (text.size() != 10 || text[4] != '-' || text[7] != '-') {
        return false;
    }
    auto year = parse_number<int>(text.substr(0, 4));
    auto month = parse_number<unsigned>(text.substr(5, 2));
    auto day = parse_number<unsigned>(text.substr(8, 2));
    // from_chars reads a minus sign for an int, so "-026" would be year -26.
    if (!year || *year < 0 || !month || !day) {
        return false;
    }
    std::chrono::year_month_day date{std::chrono::year{*year}, std::chrono::month{*month},
                                     std::chrono::day{*day}};
    return date.ok();
}

std::string to_line(const Expense& expense) {
    return std::format("{}|{}|{}|{}", expense.date, expense.amount, expense.category,
                       expense.note);
}

std::optional<Expense> from_line(const std::string& line) {
    std::istringstream in(line);
    Expense expense;
    std::string amount_text;
    std::getline(in, expense.date, '|');
    std::getline(in, amount_text, '|');
    std::getline(in, expense.category, '|');
    std::getline(in, expense.note);

    auto amount = parse_amount(amount_text);
    if (!is_date(expense.date) || !amount || expense.category.empty()) {
        return std::nullopt;
    }
    expense.amount = *amount;
    return expense;
}
