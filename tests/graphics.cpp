#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest/doctest.h"

#include "game.h"
#include "rendering/board_layout.h"
#include "rendering/palette.h"
#include "rendering/renderer.h"
#include <array>

namespace {
struct TestWindow {
    TestWindow() {
        SetConfigFlags(FLAG_WINDOW_HIDDEN);
        InitWindow(320, 240, "Sokoban graphics integration");
    }
    ~TestWindow() { CloseWindow(); }
};

struct TestTarget {
    TestTarget(int width, int height) : buffer(LoadRenderTexture(width, height)) {}
    ~TestTarget() { UnloadRenderTexture(buffer); }

    RenderTexture2D buffer;
};
}

TEST_CASE("Flyweight reuses live textures by appearance ID") {
    const TestWindow window;
    REQUIRE(IsWindowReady());
    AppearanceFactory factory;
    const auto& box = factory.get(AppearanceId::Box);
    const auto& player = factory.get(AppearanceId::Player);
    CHECK(&factory.get(AppearanceId::Box) == &box);
    CHECK(&factory.get(AppearanceId::Player) == &player);
    CHECK(IsTextureValid(box.texture()));
    CHECK(IsTextureValid(player.texture()));
    CHECK(box.texture().id != player.texture().id);
}

TEST_CASE("Renderer draws a changed puzzle state after normal game actions") {
    const TestWindow window;
    REQUIRE(IsWindowReady());
    constexpr int width = 518;
    constexpr int height = 406;
    const TestTarget target(width, height);
    REQUIRE(IsRenderTextureValid(target.buffer));
    auto level = LevelLoader::load("tests/fixtures/corridor.txt");
    level.terrain[3][4] = Tile::Goal;
    level.boxes.push_back({3, 3});
    Game game({level});
    Renderer renderer;
    const BoardLayout layout(game.world().rows(), game.world().cols(), width, height);
    const auto frame = [&] {
        BeginTextureMode(target.buffer);
        renderer.draw(game.world(), game.hud(), game.lastLevel(), width, height);
        EndTextureMode();

        // Read the completed render target instead of the window's swapped buffers.
        Image image = LoadImageFromTexture(target.buffer.texture);
        REQUIRE(IsImageValid(image));
        ImageFlipVertical(&image);
        const auto cellCenter = [&](Position position) {
            const auto cell = layout.cell(position);
            return GetImageColor(image, static_cast<int>(cell.x + cell.width / 2),
                                 static_cast<int>(cell.y + cell.height / 2));
        };
        const std::array colors{cellCenter({2, 2}), cellCenter({2, 3}), cellCenter({2, 4}), cellCenter({3, 3})};
        UnloadImage(image);
        return colors;
    };

    const auto before = frame();
    CHECK(ColorIsEqual(before[0], palette::player));
    CHECK(ColorIsEqual(before[1], palette::box));
    CHECK(ColorIsEqual(before[2], palette::floor));
    CHECK(ColorIsEqual(before[3], palette::box));

    game.handle(Action::Right);
    REQUIRE(game.world().occupiedGoalCount() == 1);
    CHECK_FALSE(game.world().won());
    const auto after = frame();
    CHECK(ColorIsEqual(after[0], palette::floor));
    CHECK(ColorIsEqual(after[1], palette::player));
    CHECK(ColorIsEqual(after[2], palette::boxOnGoal));
    CHECK(ColorIsEqual(after[3], palette::box));

    game.handle(Action::Undo);
    const auto restored = frame();
    for (std::size_t index = 0; index < before.size(); ++index) {
        CHECK(ColorIsEqual(restored[index], before[index]));
    }
}
