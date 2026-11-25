#include "game.h"
#include "commands/command.h"
#include <stdexcept>

Game::Game(std::vector<Level> levels) : levels_(std::move(levels)), world_(levels_.at(0)) {
    auto hud = std::make_unique<HUDObserver>();
    hud_ = hud.get();
    addObserver(std::move(hud));
}

void Game::addObserver(std::unique_ptr<Observer> observer) {
    if (!observer) throw std::invalid_argument("observer is null");
    observer->onEvent({EventType::LevelLoaded, index_ + 1, world_.moves(), world_.won()});
    observers_.push_back(std::move(observer));
}

void Game::notify(EventType type) {
    const GameEvent event{type, index_ + 1, world_.moves(), world_.won()};
    for (const auto& observer : observers_) observer->onEvent(event);
}

void Game::move(Direction direction) {
    if (world_.won()) return;
    const MoveCommand command(direction);
    auto before = world_.snapshot();
    if (!command.execute(world_)) {
        notify(EventType::MoveBlocked);
        return;
    }
    try {
        history_.push(std::move(before));
    } catch (...) {
        world_.restore(before);
        throw;
    }
    notify(EventType::Moved);
    if (world_.won()) notify(EventType::Won);
}

void Game::handle(Action action) {
    switch (action) {
    case Action::Up: move(Direction::Up); break;
    case Action::Down: move(Direction::Down); break;
    case Action::Left: move(Direction::Left); break;
    case Action::Right: move(Direction::Right); break;
    case Action::Undo:
        if (!history_.empty()) {
            world_.restore(history_.latest());
            history_.pop();
            notify(EventType::Undone);
        }
        break;
    case Action::Reset:
        world_ = World(levels_[index_]);
        history_.clear();
        notify(EventType::Reset);
        break;
    case Action::NextLevel:
        if (world_.won() && !lastLevel()) {
            world_ = World(levels_[index_ + 1]);
            ++index_;
            history_.clear();
            notify(EventType::LevelLoaded);
        }
        break;
    }
}
