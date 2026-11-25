#include "game.h"
#include "rendering/renderer.h"
#include "raylib.h"
#include <iostream>
#include <optional>
#include <string_view>

namespace {
std::optional<Action> actionForKey(int key) {
    switch (key) {
    case KEY_UP: return Action::Up;
    case KEY_DOWN: return Action::Down;
    case KEY_LEFT: return Action::Left;
    case KEY_RIGHT: return Action::Right;
    case KEY_Z: return Action::Undo;
    case KEY_R: return Action::Reset;
    case KEY_N: return Action::NextLevel;
    default: return std::nullopt;
    }
}

struct Window {
    Window() { InitWindow(760, 620, "Sokoban"); }
    ~Window() { CloseWindow(); }
    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;
};
}

int main(int argc, char** argv) {
    const bool smoke = argc == 2 && std::string_view(argv[1]) == "--smoke";
    try {
        Game game({LevelLoader::load("assets/levels/01.txt"),
                   LevelLoader::load("assets/levels/02.txt"),
                   LevelLoader::load("assets/levels/03.txt")});
        game.addObserver(std::make_unique<LoggerObserver>(std::clog));

        SetConfigFlags(FLAG_WINDOW_RESIZABLE);
        if (smoke) SetConfigFlags(FLAG_WINDOW_HIDDEN);
        Window window;
        if (!IsWindowReady()) return 1;
        SetWindowMinSize(520, 420);
        Renderer renderer;
        SetTargetFPS(60);
        while (!WindowShouldClose()) {
            for (int key = GetKeyPressed(); key != 0; key = GetKeyPressed()) {
                if (const auto action = actionForKey(key)) game.handle(*action);
            }
            BeginDrawing();
            renderer.draw(game.world(), game.hud(), game.lastLevel(), GetScreenWidth(), GetScreenHeight());
            EndDrawing();
            if (smoke) break;
        }
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
