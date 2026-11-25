#include "renderer.h"
#include "board_layout.h"
#include "palette.h"
#include <string>

void Renderer::drawEntity(const Entity& entity, Rectangle cell, Color tint) {
    const auto& texture = appearances_.get(entity.appearance()).texture();
    const Rectangle source{0, 0, static_cast<float>(texture.width), static_cast<float>(texture.height)};
    DrawTexturePro(texture, source, cell, Vector2{}, 0, tint);
}

void Renderer::draw(const World& world, const GameEvent& hud, bool lastLevel, int width, int height) {
    constexpr int margin = 24;
    constexpr int hudSize = 22;
    const BoardLayout layout(world.rows(), world.cols(), width, height);
    ClearBackground(palette::background);

    const std::string status = "Level " + std::to_string(hud.level) + "    Moves " + std::to_string(hud.moves);
    const std::string goals = "Goals " + std::to_string(world.occupiedGoalCount())
        + "/" + std::to_string(world.goalCount());
    DrawText(status.c_str(), margin, margin, hudSize, palette::text);
    DrawText(goals.c_str(), width - margin - MeasureText(goals.c_str(), hudSize), margin, hudSize, palette::text);

    for (int row = 0; row < world.rows(); ++row) {
        for (int col = 0; col < world.cols(); ++col) {
            const Position position{row, col};
            const auto tile = world.tile(position);
            const auto rect = layout.cell(position);
            const auto floor = (row + col) % 2 == 0 ? palette::floor : palette::floorAlternate;
            DrawRectangleRec(rect, tile == Tile::Wall ? palette::wall : floor);
            DrawRectangleLinesEx(rect, 1, palette::gridLine);
            if (tile == Tile::Goal) {
                const Vector2 center{rect.x + rect.width / 2, rect.y + rect.height / 2};
                DrawRing(center, rect.width * 0.35f, rect.width * 0.41f, 0, 360, 32, palette::goal);
            }
        }
    }
    drawEntity(world.player(), layout.cell(world.player().position()), WHITE);
    for (std::size_t index = 0; index < world.boxCount(); ++index) {
        const auto& box = world.box(index);
        const auto tint = world.tile(box.position()) == Tile::Goal ? palette::boxOnGoal : palette::box;
        drawEntity(box, layout.cell(box.position()), tint);
    }

    if (hud.won) {
        DrawText(lastLevel ? "All levels solved" : "Level solved. Press N for next level.",
                 margin, height - 65, 18, palette::text);
    }
    DrawText("Arrows  Move     Z  Undo     R  Reset", margin, height - 36, 17, palette::secondaryText);
}
