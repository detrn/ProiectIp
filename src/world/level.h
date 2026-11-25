#pragma once

#include "grid/position.h"
#include <filesystem>
#include <vector>

enum class Tile { Floor, Wall, Goal };

struct Level {
    std::vector<std::vector<Tile>> terrain;
    Position player;
    std::vector<Position> boxes;
};

class LevelLoader {
public:
    static Level load(const std::filesystem::path& path);
};
