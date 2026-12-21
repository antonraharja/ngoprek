#include "counter.h"

void WordCounter::add(const std::string& word) {
    ++counts_[word];
}

int WordCounter::count(const std::string& word) const {
    return counts_.contains(word) ? counts_.at(word) : 0;
}
