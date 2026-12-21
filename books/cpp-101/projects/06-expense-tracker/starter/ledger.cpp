#include "ledger.h"

// TODO: replace these bodies. Run the tests after each one.

void Ledger::add(const Expense& expense) {
    expenses_.push_back(expense);
}

bool Ledger::remove(std::size_t number) {
    return number == 0;
}

long long Ledger::total() const {
    return 0;
}

std::map<std::string, long long> Ledger::totals_by_category() const {
    return {};
}

Ledger Ledger::load(std::istream& in) {
    std::string line;
    std::getline(in, line);
    return {};
}

void Ledger::save(std::ostream& out) const {
    out << expenses_.size() << "\n";
}
