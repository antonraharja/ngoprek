#include "playlist.h"

void Playlist::add(const std::string& song) {
    songs_.push_back(song);
}

void Playlist::next() {
    if (!songs_.empty()) {
        position_ = (position_ + 1) % songs_.size();
    }
}

std::string Playlist::current() const {
    return songs_.empty() ? "(empty)" : songs_[position_];
}
