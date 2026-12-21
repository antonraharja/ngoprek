// Final project: Expense Tracker (starter).
//
// Build: cmake -S . -B build && cmake --build build
// Run:   ./build/expenses

#include "ledger.h"

#include <iostream>
#include <string>
#include <vector>

int main(int argc, char* argv[]) {
    const std::vector<std::string> arguments(argv + 1, argv + argc);
    if (arguments.empty()) {
        std::cerr << "usage: expenses COMMAND\n";
        return 1;
    }
    // TODO: add, list, summary and remove, one function for each.
    std::cerr << "expenses: unknown command " << arguments[0] << "\n";
    return 1;
}
