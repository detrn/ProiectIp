#pragma once

#include <cstddef>
#include <ostream>

enum class EventType { LevelLoaded, Moved, MoveBlocked, Undone, Reset, Won };

struct GameEvent {
    EventType type;
    std::size_t level;
    std::size_t moves;
    bool won;
};

class Observer {
public:
    virtual ~Observer() = default;
    virtual void onEvent(const GameEvent& event) = 0;
};

class HUDObserver final : public Observer {
public:
    void onEvent(const GameEvent& event) override { state_ = event; }
    const GameEvent& state() const { return state_; }

private:
    GameEvent state_{EventType::LevelLoaded, 1, 0, false};
};

class LoggerObserver final : public Observer {
public:
    explicit LoggerObserver(std::ostream& out) : out_(out) {}
    void onEvent(const GameEvent& event) override;

private:
    std::ostream& out_;
};
