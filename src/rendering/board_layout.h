#pragma once

#include "grid/position.h"
#include "raylib.h"
#include <algorithm>

class BoardLayout {
public:
    BoardLayout(int rows, int cols, int width, int height) {
        constexpr float topMargin = 64;
        constexpr float bottomMargin = 88;
        const float boardAreaHeight = height - topMargin - bottomMargin;
        size_ = std::min({64.0f, (width - 48.0f) / cols, boardAreaHeight / rows});
        left_ = (width - cols * size_) / 2;
        top_ = topMargin + (boardAreaHeight - rows * size_) / 2;
    }

    Rectangle cell(Position position) const {
        return Rectangle{left_ + position.col * size_, top_ + position.row * size_, size_, size_};
    }

private:
    float size_;
    float left_;
    float top_;
};
