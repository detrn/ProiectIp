#pragma once

struct Position {
    int row;
    int col;

    bool operator==(Position other) const { return row == other.row && col == other.col; }
};

enum class Direction { Up, Down, Left, Right };
