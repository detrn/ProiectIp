#pragma once

#include "entity.h"
#include <memory>

class EntityCreator {
public:
    virtual ~EntityCreator() = default;
    virtual std::unique_ptr<Entity> create(Position position) const = 0;
};

class PlayerCreator final : public EntityCreator {
public:
    std::unique_ptr<Entity> create(Position position) const override {
        return std::make_unique<Player>(position);
    }
};

class BoxCreator final : public EntityCreator {
public:
    std::unique_ptr<Entity> create(Position position) const override {
        return std::make_unique<Box>(position);
    }
};
