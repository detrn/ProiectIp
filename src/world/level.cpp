#include "level.h"
#include <fstream>
#include <stdexcept>
#include <string>

Level LevelLoader::load(const std::filesystem::path& path) {
    const auto fail = [&path](const std::string& message) {
        return std::runtime_error(path.string() + ": " + message);
    };
    std::ifstream input(path);
    if (!input) throw fail("cannot open level");

    Level level{};
    bool hasPlayer = false;
    std::size_t goals = 0;
    std::string line;
    while (std::getline(input, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        const auto row = static_cast<int>(level.terrain.size());
        if (line.empty() || (row > 0 && line.size() != level.terrain.front().size())) {
            throw fail("invalid width on row " + std::to_string(row + 1));
        }
        auto& tiles = level.terrain.emplace_back();
        for (std::size_t col = 0; col < line.size(); ++col) {
            const Position position{row, static_cast<int>(col)};
            switch (line[col]) {
            case '0': tiles.push_back(Tile::Floor); break;
            case '1': tiles.push_back(Tile::Wall); break;
            case '2':
                if (hasPlayer) throw fail("multiple player positions");
                hasPlayer = true;
                level.player = position;
                tiles.push_back(Tile::Floor);
                break;
            case '3':
                level.boxes.push_back(position);
                tiles.push_back(Tile::Floor);
                break;
            case '4':
                ++goals;
                tiles.push_back(Tile::Goal);
                break;
            default:
                throw fail("unknown tile on row " + std::to_string(row + 1)
                           + ", column " + std::to_string(col + 1));
            }
        }
    }
    if (input.bad()) throw fail("error reading level");
    if (!hasPlayer) throw fail("missing player position");
    if (goals == 0 || level.boxes.size() < goals) {
        throw fail("level needs at least one goal and enough boxes to fill all goals");
    }
    return level;
}
