#include "renderer.h"
#include <algorithm>
#include <string>

void Renderer::drawEntity(const Entity& entity, Rectangle cell) {
    const auto& texture = appearances_.get(entity.appearance()).texture();
    const Rectangle source{0, 0, static_cast<float>(texture.width), static_cast<float>(texture.height)};
    DrawTexturePro(texture, source, cell, Vector2{}, 0, WHITE);
}

void Renderer::draw(const World& world, const GameEvent& hud, bool lastLevel) {
    constexpr Color background{243, 241, 236, 255};
    constexpr Color floor{228, 226, 221, 255};
    constexpr Color wall{104, 110, 113, 255};
    constexpr Color goal{134, 146, 108, 255};
    constexpr Color text{49, 54, 57, 255};

    ClearBackground(background);
    const float width = static_cast<float>(GetScreenWidth());
    const float height = static_cast<float>(GetScreenHeight());
    const float size = std::min({56.0f, (width - 36) / world.cols(), (height - 156) / world.rows()});
    const float left = (width - size * world.cols()) / 2;
    const float top = 64 + (height - 156 - size * world.rows()) / 2;
    const auto cell = [=](Position position) {
        return Rectangle{left + position.col * size, top + position.row * size, size, size};
    };

    const std::string status = "Level " + std::to_string(hud.level) + "    Moves " + std::to_string(hud.moves);
    DrawText(status.c_str(), 22, 22, 22, text);
    for (int row = 0; row < world.rows(); ++row) {
        for (int col = 0; col < world.cols(); ++col) {
            const Position position{row, col};
            const auto tile = world.tile(position);
            const auto rect = cell(position);
            DrawRectangleRec(rect, tile == Tile::Wall ? wall : floor);
            DrawRectangleLinesEx(rect, 1, background);
            if (tile == Tile::Goal) {
                DrawCircleLines(static_cast<int>(rect.x + size / 2),
                                static_cast<int>(rect.y + size / 2), size * 0.43f, goal);
            }
        }
    }
    drawEntity(world.player(), cell(world.player().position()));
    for (std::size_t index = 0; index < world.boxCount(); ++index) {
        const auto& box = world.box(index);
        drawEntity(box, cell(box.position()));
    }

    if (hud.won) {
        DrawText(lastLevel ? "All levels solved" : "Level solved. Press N for next level.",
                 22, GetScreenHeight() - 68, 18, text);
    }
    DrawText("Arrows  Move     Z  Undo     R  Reset", 22, GetScreenHeight() - 36, 17, text);
}
