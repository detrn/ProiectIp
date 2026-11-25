#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest/doctest.h"

#include "rendering/renderer.h"
#include "game.h"

namespace {
struct TestWindow {
    TestWindow() {
        SetConfigFlags(FLAG_WINDOW_HIDDEN);
        InitWindow(620, 520, "Sokoban graphics integration");
    }
    ~TestWindow() { CloseWindow(); }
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
    Game game({LevelLoader::load("assets/levels/01.txt")});
    Renderer renderer;
    const auto frame = [&] {
        BeginDrawing();
        renderer.draw(game.world(), game.hud(), game.lastLevel());
        EndDrawing();
        return LoadImageFromScreen();
    };
    Image before = frame();
    CHECK(IsImageValid(before));
    const Color beforeCenter = GetImageColor(before, 310, 246);
    UnloadImage(before);

    game.handle(Action::Right);
    REQUIRE(game.world().won());
    Image after = frame();
    CHECK(IsImageValid(after));
    const Color afterCenter = GetImageColor(after, 310, 246);
    UnloadImage(after);
    CHECK(beforeCenter.r == 138);
    CHECK(afterCenter.r == 64);
}
