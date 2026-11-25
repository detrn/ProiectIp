#pragma once

#include "entities/entity.h"
#include "history/world_memento.h"
#include "level.h"
#include <memory>

class World {
public:
    explicit World(const Level& level);

    int rows() const { return static_cast<int>(terrain_.size()); }
    int cols() const { return static_cast<int>(terrain_.front().size()); }
    Tile tile(Position position) const { return terrain_[position.row][position.col]; }
    const Entity& player() const { return *player_; }
    std::size_t boxCount() const { return boxes_.size(); }
    const Entity& box(std::size_t index) const { return *boxes_.at(index); }
    std::size_t moves() const { return moves_; }
    std::size_t goalCount() const { return goalCount_; }
    std::size_t occupiedGoalCount() const;
    bool move(Direction direction);
    bool won() const;
    WorldMemento snapshot() const;
    void restore(const WorldMemento& snapshot);

private:
    bool walkable(Position position) const;
    Entity* boxAt(Position position) const;

    std::vector<std::vector<Tile>> terrain_;
    std::unique_ptr<Entity> player_;
    std::vector<std::unique_ptr<Entity>> boxes_;
    std::size_t moves_ = 0;
    std::size_t goalCount_ = 0;
};
