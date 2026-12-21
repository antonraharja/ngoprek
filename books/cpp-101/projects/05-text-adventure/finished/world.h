// The map of the game: rooms, the doors between them, and the items.
#pragma once

#include <map>
#include <memory>
#include <string>
#include <vector>

struct Room {
    std::string name;
    std::string description;
    std::map<std::string, Room*> exits;  // direction to room, not owned
    std::vector<std::string> items;
};

class World {
public:
    // Creates a room. The world owns it and it stays at its address.
    Room& add_room(const std::string& name, const std::string& description);

    // A door from a to b, and the way back.
    void connect(Room& a, const std::string& direction, Room& b, const std::string& back);

private:
    std::vector<std::unique_ptr<Room>> rooms_;
};
