#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest/doctest.h"

#include "commands/command.h"
#include "entities/entity_creator.h"
#include "game.h"
#include <array>
#include <fstream>
#include <sstream>
#include <string_view>

namespace {
Level corridor() { return LevelLoader::load("tests/fixtures/corridor.txt"); }

class RecordingObserver final : public Observer {
public:
    explicit RecordingObserver(std::vector<GameEvent>& events) : events_(events) {}
    void onEvent(const GameEvent& event) override { events_.push_back(event); }

private:
    std::vector<GameEvent>& events_;
};

class LevelFile {
public:
    explicit LevelFile(const char* contents) {
        std::filesystem::create_directories("build");
        std::ofstream file(path);
        file << contents;
        file.close();
        if (!file) throw std::runtime_error("cannot write temporary level");
    }
    ~LevelFile() {
        std::error_code ignored;
        std::filesystem::remove(path, ignored);
    }

    const std::filesystem::path path{"build/logic-test-level.txt"};
};
}

TEST_CASE("LevelLoader separates terrain and entities and accepts CRLF") {
    const LevelFile file("11111\r\n12341\r\n11111\r\n");
    const auto level = LevelLoader::load(file.path);
    CHECK(level.player == Position{1, 1});
    REQUIRE(level.boxes.size() == 1);
    CHECK(level.boxes.front() == Position{1, 2});
    CHECK(level.terrain[1][1] == Tile::Floor);
    CHECK(level.terrain[1][2] == Tile::Floor);
    CHECK(level.terrain[1][3] == Tile::Goal);
}

TEST_CASE("LevelLoader rejects malformed levels") {
    for (const char* contents : {"", "1341\n", "2234\n", "2354\n", "2346\n", "234\n11\n",
                                 "2311\n", "2344\n"}) {
        CAPTURE(contents);
        const LevelFile file(contents);
        CHECK_THROWS_AS(LevelLoader::load(file.path), std::runtime_error);
    }
    CHECK_THROWS_AS(LevelLoader::load("build/absent-level.txt"), std::runtime_error);
}

TEST_CASE("Factory Method creates polymorphic entities through the creator interface") {
    const PlayerCreator playerCreator;
    const BoxCreator boxCreator;
    const EntityCreator& player = playerCreator;
    const EntityCreator& box = boxCreator;
    const Position origin{1, 2};
    const auto createdPlayer = player.create(origin);
    const auto createdBox = box.create(origin);
    CHECK(dynamic_cast<Player*>(createdPlayer.get()) != nullptr);
    CHECK(dynamic_cast<Box*>(createdBox.get()) != nullptr);
    CHECK(createdPlayer->position() == origin);
    CHECK(createdPlayer->appearance() != createdBox->appearance());
}

TEST_CASE("World counts successful steps and blocks walls and board edges") {
    World world(corridor());
    CHECK(world.move(Direction::Up));
    CHECK_FALSE(world.move(Direction::Up));
    CHECK(world.player().position() == Position{1, 2});
    CHECK(world.moves() == 1);
    World open(Level{{{Tile::Floor, Tile::Floor, Tile::Goal}}, {0, 0}, {{0, 1}}});
    CHECK_FALSE(open.move(Direction::Left));
    CHECK(open.moves() == 0);
}

TEST_CASE("MoveCommand pushes a box, wins and permits Memento restoration") {
    World world(corridor());
    CHECK(world.goalCount() == 1);
    CHECK(world.occupiedGoalCount() == 0);
    const auto before = world.snapshot();
    const MoveCommand move(Direction::Right);
    const Command& command = move;
    REQUIRE(command.execute(world));
    CHECK(world.won());
    CHECK(world.occupiedGoalCount() == 1);
    CHECK(world.player().position() == Position{2, 3});
    CHECK(world.box(0).position() == Position{2, 4});
    CHECK(world.moves() == 1);
    world.restore(before);
    CHECK_FALSE(world.won());
    CHECK(world.occupiedGoalCount() == 0);
    CHECK(world.player().position() == Position{2, 2});
    CHECK(world.box(0).position() == Position{2, 3});
    CHECK(world.moves() == 0);
    CHECK(world.tile({2, 4}) == Tile::Goal);
}

TEST_CASE("Pushing into a wall or into another box leaves the world unchanged") {
    const LevelFile file("1111111\n1233041\n1111111\n");
    World twoBoxes(LevelLoader::load(file.path));
    CHECK_FALSE(twoBoxes.move(Direction::Right));
    CHECK(twoBoxes.player().position() == Position{1, 1});
    CHECK(twoBoxes.box(0).position() == Position{1, 2});
    CHECK(twoBoxes.box(1).position() == Position{1, 3});
    CHECK(twoBoxes.moves() == 0);
    World wall(Level{{{Tile::Floor, Tile::Floor, Tile::Wall, Tile::Goal}}, {0, 0}, {{0, 1}}});
    CHECK_FALSE(wall.move(Direction::Right));
    CHECK(wall.moves() == 0);
}

TEST_CASE("Blocked movement does not enter history and Reset clears history") {
    Game game({corridor()});
    game.handle(Action::Up);
    game.handle(Action::Up);
    CHECK(game.hud().type == EventType::MoveBlocked);
    game.handle(Action::Undo);
    CHECK(game.world().moves() == 0);
    CHECK(game.world().player().position() == Position{2, 2});
    game.handle(Action::Right);
    CHECK(game.hud().won);
    game.handle(Action::Undo);
    CHECK_FALSE(game.hud().won);
    game.handle(Action::Right);
    game.handle(Action::Reset);
    CHECK(game.hud().type == EventType::Reset);
    CHECK(game.world().moves() == 0);
    CHECK(game.world().box(0).position() == Position{2, 3});
    game.handle(Action::Undo);
    CHECK(game.hud().type == EventType::Reset);
}

TEST_CASE("Observers receive typed events synchronously and independently") {
    std::vector<GameEvent> events;
    std::ostringstream log;
    Game game({corridor()});
    game.addObserver(std::make_unique<RecordingObserver>(events));
    game.addObserver(std::make_unique<LoggerObserver>(log));
    game.handle(Action::Right);
    REQUIRE(events.size() == 3);
    CHECK(events[0].type == EventType::LevelLoaded);
    CHECK(events[1].type == EventType::Moved);
    CHECK(events[2].type == EventType::Won);
    CHECK(events[2].level == 1);
    CHECK(events[2].moves == 1);
    CHECK(events[2].won);
    CHECK(game.hud().type == EventType::Won);
    CHECK(log.str().find("Level 1: solved (1 moves)") != std::string::npos);
}

TEST_CASE("All bundled levels are solvable and transitions clear history") {
    Game game({LevelLoader::load("assets/levels/01.txt"), LevelLoader::load("assets/levels/02.txt"),
               LevelLoader::load("assets/levels/03.txt")});
    constexpr std::array<std::string_view, 3> solutions{
        "URULDLUUUULLDRRRLDDRRUU",
        "URLLLLUUURRRRDDDLLUULURRURRDDLUDDDRDRULU",
        "UULDUULLRRURRDLDDDLULLULUDLUUDRRULLLLRRUUURULLRDDLLLDDRDDDLLUURURDDUURRDDDLLL"
    };
    constexpr std::string_view directions = "UDLR";
    constexpr std::array actions{Action::Up, Action::Down, Action::Left, Action::Right};

    game.handle(Action::NextLevel);
    CHECK(game.hud().level == 1);
    for (std::size_t level = 0; level < solutions.size(); ++level) {
        CAPTURE(level + 1);
        REQUIRE(game.hud().level == level + 1);
        CHECK(game.world().boxCount() == level + 2);
        CHECK(game.world().goalCount() == game.world().boxCount());
        CHECK(game.world().occupiedGoalCount() == 0);
        game.handle(Action::Undo);
        CHECK(game.hud().type == EventType::LevelLoaded);
        CHECK(game.world().moves() == 0);

        for (char step : solutions[level]) {
            const auto direction = directions.find(step);
            REQUIRE(direction != std::string_view::npos);
            game.handle(actions[direction]);
        }
        CHECK(game.world().moves() == solutions[level].size());
        CHECK(game.world().occupiedGoalCount() == game.world().goalCount());
        REQUIRE(game.world().won());
        game.handle(Action::NextLevel);
    }
    CHECK(game.lastLevel());
    CHECK(game.hud().won);
    CHECK(game.hud().level == solutions.size());
}
