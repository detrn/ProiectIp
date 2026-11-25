#include "observer.h"

void LoggerObserver::onEvent(const GameEvent& event) {
    const char* action = "";
    switch (event.type) {
    case EventType::LevelLoaded: action = "loaded"; break;
    case EventType::Moved: action = "moved"; break;
    case EventType::MoveBlocked: action = "blocked"; break;
    case EventType::Undone: action = "undone"; break;
    case EventType::Reset: action = "reset"; break;
    case EventType::Won: action = "solved"; break;
    }
    out_ << "Level " << event.level << ": " << action << " (" << event.moves << " moves)\n";
}
