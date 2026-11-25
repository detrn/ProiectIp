#pragma once

#include "grid/position.h"
#include <cstddef>
#include <vector>

class WorldMemento {
    friend class World;

    WorldMemento(Position player, std::size_t moves) : player_(player), moves_(moves) {}

    Position player_;
    std::size_t moves_;
    std::vector<Position> boxes_;
};
