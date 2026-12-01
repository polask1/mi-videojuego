#pragma once
#include "raylib.h"
#include <vector>

enum class TileType {
    EMPTY = 0,
    SOLID_WALL = 1,
    ICE_BLOCK = 2,
    ICE_POWER = 3
};

enum class PowerKind {
    NONE = 0,
    SPEED = 1,
    RANGE = 2
};

struct PowerDrop {
    int row;
    int col;
    PowerKind kind;
    bool collected;
};

class Map {
public:
    static const int ROWS = 11;
    static const int COLS = 15;
    static const int TILE_SIZE = 48;

    Map();

    void Reset();
    bool IsWalkable(int row, int col) const;
    bool IsSolidWall(int row, int col) const;
    bool BreakTile(int row, int col);
    PowerKind CollectPowerAt(int row, int col);
    void Draw() const;

private:
    int grid[ROWS][COLS];
    std::vector<PowerDrop> powerDrops;
    int powerToggle;
};
