// A class split into a header and a source file.
#pragma once

#include <map>
#include <string>

class WordCounter {
public:
    void add(const std::string& word);
    int count(const std::string& word) const;
    bool empty() const { return counts_.empty(); }

private:
    std::map<std::string, int> counts_;
};
