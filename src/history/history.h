#pragma once

#include "world_memento.h"
#include <utility>

class History {
public:
    void push(WorldMemento&& state) { states_.push_back(std::move(state)); }
    bool empty() const { return states_.empty(); }
    const WorldMemento& latest() const { return states_.back(); }
    void pop() { states_.pop_back(); }
    void clear() { states_.clear(); }

private:
    std::vector<WorldMemento> states_;
};
