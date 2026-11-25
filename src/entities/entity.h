#pragma once

#include "grid/position.h"

enum class AppearanceId { Player, Box };

class Entity {
public:
    virtual ~Entity() = default;
    virtual AppearanceId appearance() const = 0;
    Position position() const { return position_; }

protected:
    explicit Entity(Position position) : position_(position) {}

private:
    friend class World;
    Position position_;
};

class Player final : public Entity {
public:
    explicit Player(Position position) : Entity(position) {}
    AppearanceId appearance() const override { return AppearanceId::Player; }
};

class Box final : public Entity {
public:
    explicit Box(Position position) : Entity(position) {}
    AppearanceId appearance() const override { return AppearanceId::Box; }
};
