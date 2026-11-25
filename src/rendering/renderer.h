#pragma once

#include "appearance_factory.h"
#include "observers/observer.h"
#include "world/world.h"

class Renderer {
public:
    void draw(const World& world, const GameEvent& hud, bool lastLevel, int width, int height);

private:
    void drawEntity(const Entity& entity, Rectangle cell, Color tint);

    AppearanceFactory appearances_;
};
