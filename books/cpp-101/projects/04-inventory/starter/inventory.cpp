#include "inventory.h"

// TODO: replace these three bodies.

bool Inventory::add(const std::string& name, int quantity, long long price) {
    items_.push_back({name, quantity, price});
    return true;
}

bool Inventory::remove(const std::string& name, int quantity) {
    // Placeholder: refuses everything. The two casts only use the
    // parameters, so that -Wextra does not warn that they are unused.
    static_cast<void>(name);
    static_cast<void>(quantity);
    return false;
}

long long Inventory::total_value() const {
    return 0;
}
