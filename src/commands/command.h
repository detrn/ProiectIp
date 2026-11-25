#pragma once

#include "world/world.h"

class Command {
public:
    virtual ~Command() = default;
    virtual bool execute(World& world) const = 0;
};

class MoveCommand final : public Command {
public:
    explicit MoveCommand(Direction direction) : direction_(direction) {}
    bool execute(World& world) const override { return world.move(direction_); }

private:
    Direction direction_;
};
