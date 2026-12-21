#include "world.h"

Room& World::add_room(const std::string& name, const std::string& description) {
    rooms_.push_back(std::make_unique<Room>());
    Room& room = *rooms_.back();
    room.name = name;
    room.description = description;
    return room;
}

void World::connect(Room& a, const std::string& direction, Room& b, const std::string& back) {
    // TODO: add b to the exits of a, and a to the exits of b.
    a.exits[direction] = nullptr;
    b.exits[back] = nullptr;
}
