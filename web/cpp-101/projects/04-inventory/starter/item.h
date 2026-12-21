// One kind of item in the shop.
#pragma once

#include <string>

struct Item {
    std::string name;
    int quantity = 0;
    long long price = 0;  // for one piece, in rupiah
};
