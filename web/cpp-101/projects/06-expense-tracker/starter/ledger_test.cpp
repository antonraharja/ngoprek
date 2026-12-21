// Tests for expense.cpp and ledger.cpp.
#include "check.h"
#include "ledger.h"

#include <sstream>
#include <stdexcept>
#include <string>

void test_parse_amount() {
    check(parse_amount("25000") == 25000);
    check(!parse_amount("0"));
    check(!parse_amount("-5"));
    check(!parse_amount("12x"));
    check(!parse_amount(""));
}

void test_is_date() {
    check(is_date("2026-03-09"));
    check(is_date("2028-02-29"));
    check(!is_date("2026-02-29"));
    check(!is_date("2026-13-01"));
    check(!is_date("2026-3-9"));
    check(!is_date("-026-03-09"));
    check(!is_date("yesterday!"));
}

void test_lines() {
    const Expense lunch{"2026-03-09", 25000, "food", "lunch | with Arif"};
    check(to_line(lunch) == "2026-03-09|25000|food|lunch | with Arif");
    check(from_line(to_line(lunch)) == lunch);
    check(from_line("2026-03-09|25000|food|").has_value());
    check(!from_line("2026-03-09|25000"));
    check(!from_line("2026-03-09|many|food|lunch"));
}

void test_ledger() {
    Ledger ledger;
    ledger.add({"2026-03-10", 15000, "transport", "bus"});
    ledger.add({"2026-03-09", 25000, "food", "lunch"});
    ledger.add({"2026-03-11", 5000, "food", "tea"});

    check(ledger.expenses().at(0).note == "lunch");
    check(ledger.total() == 45000);
    check(ledger.totals_by_category()["food"] == 30000);

    check(!ledger.remove(0));
    check(!ledger.remove(4));
    check(ledger.remove(1));
    check(ledger.total() == 20000);
}

void test_load_and_save() {
    const std::string text = "2026-03-09|25000|food|lunch\n2026-03-10|15000|transport|bus\n";
    std::istringstream in(text);
    std::ostringstream out;  // like std::cout, but collects the text in a string
    Ledger::load(in).save(out);
    check(out.str() == text);

    std::istringstream bad("2026-03-09|25000|food|lunch\nnonsense\n");
    bool thrown = false;
    try {
        Ledger::load(bad);
    } catch (const std::runtime_error& error) {
        thrown = std::string(error.what()).find("line 2") != std::string::npos;
    }
    check(thrown);
}

int main() {
    test_parse_amount();
    test_is_date();
    test_lines();
    test_ledger();
    test_load_and_save();
    if (failures == 0) {
        std::cout << "all checks passed\n";
    }
    return failures == 0 ? 0 : 1;
}
