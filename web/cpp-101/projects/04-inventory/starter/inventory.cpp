#include "inventory.h"

// TODO: replace these three bodies.

bool Inventory::add(const std::string& name, int quantity, long long price) {
    items_.push_back({name, quantity, price});
    return true;
}

bool Inventory::remove(const std::string& name, int quantity) {
    return name.empty() && quantity > 0;
}

long long Inventory::total_value() const {
    return 0;
}
