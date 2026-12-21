// All the items of the shop. Names are unique.
#pragma once

#include "item.h"

#include <string>
#include <vector>

class Inventory {
public:
    // Adds pieces. A new name creates an item; a known one gets the
    // new price. False if the quantity or the price is not valid.
    bool add(const std::string& name, int quantity, long long price);

    // Takes pieces out. False if there are not enough.
    bool remove(const std::string& name, int quantity);

    long long total_value() const;
    const std::vector<Item>& items() const { return items_; }

private:
    std::vector<Item> items_;
};
