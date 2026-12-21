#pragma once

#include <string>
#include <vector>

class Playlist {
public:
    void add(const std::string& song);
    void next();
    std::string current() const;

private:
    std::vector<std::string> songs_;
    std::size_t position_ = 0;
};
