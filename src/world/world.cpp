#include "world.h"
#include "entities/entity_creator.h"
#include <algorithm>
#include <stdexcept>

World::World(const Level& level)
    : terrain_(level.terrain), player_(PlayerCreator{}.create(level.player)) {
    for (const auto position : level.boxes) boxes_.push_back(BoxCreator{}.create(position));
}

bool World::walkable(Position position) const {
    return position.row >= 0 && position.row < rows()
        && position.col >= 0 && position.col < cols() && tile(position) != Tile::Wall;
}

Entity* World::boxAt(Position position) const {
    const auto found = std::find_if(boxes_.begin(), boxes_.end(), [position](const auto& box) {
        return box->position() == position;
    });
    return found == boxes_.end() ? nullptr : found->get();
}

bool World::move(Direction direction) {
    const Position origin = player_->position();
    Position destination = origin;
    switch (direction) {
    case Direction::Up: --destination.row; break;
    case Direction::Down: ++destination.row; break;
    case Direction::Left: --destination.col; break;
    case Direction::Right: ++destination.col; break;
    }
    if (!walkable(destination)) return false;
    if (auto* box = boxAt(destination)) {
        const Position beyond{destination.row + (destination.row - origin.row),
                              destination.col + (destination.col - origin.col)};
        if (!walkable(beyond) || boxAt(beyond)) return false;
        box->position_ = beyond;
    }
    player_->position_ = destination;
    ++moves_;
    return true;
}

bool World::won() const {
    bool hasGoal = false;
    for (int row = 0; row < rows(); ++row) {
        for (int col = 0; col < cols(); ++col) {
            const Position position{row, col};
            if (tile(position) != Tile::Goal) continue;
            hasGoal = true;
            if (!boxAt(position)) return false;
        }
    }
    return hasGoal;
}

WorldMemento World::snapshot() const {
    WorldMemento state(player_->position(), moves_);
    for (const auto& box : boxes_) state.boxes_.push_back(box->position());
    return state;
}

void World::restore(const WorldMemento& state) {
    if (state.boxes_.size() != boxes_.size()) throw std::invalid_argument("incompatible world snapshot");
    player_->position_ = state.player_;
    moves_ = state.moves_;
    for (std::size_t index = 0; index < boxes_.size(); ++index) {
        boxes_[index]->position_ = state.boxes_[index];
    }
}
