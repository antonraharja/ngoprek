#include "inventory.h"

#include <algorithm>

bool Inventory::add(const std::string& name, int quantity, long long price) {
    if (name.empty() || quantity <= 0 || price < 0) {
        return false;
    }
    auto item = std::ranges::find(items_, name, &Item::name);
    if (item == items_.end()) {
        items_.push_back({name, quantity, price});
        std::ranges::sort(items_, {}, &Item::name);
    } else {
        item->quantity += quantity;
        item->price = price;
    }
    return true;
}

bool Inventory::remove(const std::string& name, int quantity) {
    auto item = std::ranges::find(items_, name, &Item::name);
    if (item == items_.end() || quantity <= 0 || quantity > item->quantity) {
        return false;
    }
    item->quantity -= quantity;
    if (item->quantity == 0) {
        items_.erase(item);
    }
    return true;
}

long long Inventory::total_value() const {
    long long total = 0;
    for (const Item& item : items_) {
        total += item.quantity * item.price;
    }
    return total;
}
