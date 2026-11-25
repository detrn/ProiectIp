CXX ?= c++
CPPFLAGS += -Isrc -Iinclude -isystem extern
CXXFLAGS ?= -O2 -g
CXXFLAGS += -std=c++17 -Wall -Wextra -Wpedantic
RAYLIB_LDLIBS ?= -l:libGL.so.1 -l:libX11.so.6 -lm -lpthread -ldl -lrt

CORE := src/game.cpp src/world/level.cpp src/world/world.cpp src/observers/observer.cpp
RENDERING := src/rendering/renderer.cpp src/rendering/appearance_factory.cpp
APP := src/main.cpp $(RENDERING)
LOGIC_TEST := tests/logic.cpp
GRAPHICS_TEST := tests/graphics.cpp
objects = $(addprefix build/,$(1:.cpp=.o))

.PHONY: all run test test-graphics clean
all: build/roboban

build/roboban: $(call objects,$(CORE) $(APP)) extern/libraylib.a
	$(CXX) $(LDFLAGS) -o $@ $^ $(RAYLIB_LDLIBS) $(LDLIBS)

build/logic-tests: $(call objects,$(CORE) $(LOGIC_TEST))
	$(CXX) $(LDFLAGS) -o $@ $^ $(LDLIBS)

build/graphics-tests: $(call objects,$(CORE) $(RENDERING) $(GRAPHICS_TEST)) extern/libraylib.a
	$(CXX) $(LDFLAGS) -o $@ $^ $(RAYLIB_LDLIBS) $(LDLIBS)

build/%.o: %.cpp
	@mkdir -p $(@D)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

run: build/roboban
	./build/roboban

test: build/logic-tests
	./build/logic-tests

test-graphics: build/graphics-tests
	./build/graphics-tests

clean:
	rm -rf build

-include $(patsubst %.o,%.d,$(call objects,$(CORE) $(APP) $(LOGIC_TEST) $(GRAPHICS_TEST)))
