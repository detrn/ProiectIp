#pragma once

#include "history/history.h"
#include "observers/observer.h"
#include "world/world.h"

enum class Action { Up, Down, Left, Right, Undo, Reset, NextLevel };

class Game {
public:
    explicit Game(std::vector<Level> levels);
    void addObserver(std::unique_ptr<Observer> observer);
    void handle(Action action);
    const World& world() const { return world_; }
    const GameEvent& hud() const { return hud_->state(); }
    bool lastLevel() const { return index_ + 1 == levels_.size(); }

private:
    void notify(EventType type);
    void move(Direction direction);

    std::vector<Level> levels_;
    std::size_t index_ = 0;
    World world_;
    History history_;
    std::vector<std::unique_ptr<Observer>> observers_;
    HUDObserver* hud_;
};
