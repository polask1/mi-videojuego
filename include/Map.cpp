#include "Map.hpp"

Map::Map() : powerToggle(0) {
    Reset();
}

void Map::Reset() {
    int initial[ROWS][COLS] = {
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,0,0,2,3,2,0,0,0,2,3,2,0,0,1},
        {1,0,1,2,1,2,1,0,1,2,1,2,1,0,1},
        {1,2,2,0,0,2,2,3,2,2,0,0,2,2,1},
        {1,3,1,0,1,0,1,2,1,0,1,0,1,3,1},
        {1,2,0,0,2,2,0,0,0,2,2,0,0,2,1},
        {1,3,1,0,1,0,1,2,1,0,1,0,1,3,1},
        {1,2,2,0,0,2,2,3,2,2,0,0,2,2,1},
        {1,0,1,2,1,2,1,0,1,2,1,2,1,0,1},
        {1,0,0,2,3,2,0,0,0,2,3,2,0,0,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    };

    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            grid[r][c] = initial[r][c];
        }
    }

    powerDrops.clear();
    powerToggle = 0;
}

bool Map::IsWalkable(int row, int col) const {
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) return false;
    return grid[row][col] == static_cast<int>(TileType::EMPTY);
}

bool Map::IsSolidWall(int row, int col) const {
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) return true;
    return grid[row][col] == static_cast<int>(TileType::SOLID_WALL);
}

bool Map::BreakTile(int row, int col) {
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) return false;

    int val = grid[row][col];
    if (val == static_cast<int>(TileType::ICE_BLOCK)) {
        grid[row][col] = static_cast<int>(TileType::EMPTY);
        return true;
    }

    if (val == static_cast<int>(TileType::ICE_POWER)) {
        grid[row][col] = static_cast<int>(TileType::EMPTY);
        PowerKind kind = (powerToggle % 2 == 0) ? PowerKind::SPEED : PowerKind::RANGE;
        powerToggle++;
        powerDrops.push_back({row, col, kind, false});
        return true;
    }

    return false;
}

PowerKind Map::CollectPowerAt(int row, int col) {
    for (auto& drop : powerDrops) {
        if (!drop.collected && drop.row == row && drop.col == col) {
            drop.collected = true;
            return drop.kind;
        }
    }
    return PowerKind::NONE;
}

void Map::Draw() const {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            int x = c * TILE_SIZE;
            int y = r * TILE_SIZE;

            if (grid[r][c] == static_cast<int>(TileType::SOLID_WALL)) {
                DrawRectangle(x, y, TILE_SIZE, TILE_SIZE, DARKBROWN);
                DrawRectangleLines(x, y, TILE_SIZE, TILE_SIZE, BLACK);
            } else if (grid[r][c] == static_cast<int>(TileType::ICE_BLOCK)) {
                DrawRectangle(x + 2, y + 2, TILE_SIZE - 4, TILE_SIZE - 4, SKYBLUE);
                DrawRectangleLines(x + 2, y + 2, TILE_SIZE - 4, TILE_SIZE - 4, BLUE);
            } else if (grid[r][c] == static_cast<int>(TileType::ICE_POWER)) {
                DrawRectangle(x + 2, y + 2, TILE_SIZE - 4, TILE_SIZE - 4, SKYBLUE);
                DrawRectangleLines(x + 2, y + 2, TILE_SIZE - 4, TILE_SIZE - 4, BLUE);
                DrawCircle(x + TILE_SIZE / 2, y + TILE_SIZE / 2, 5, GOLD);
            } else {
                DrawRectangleLines(x, y, TILE_SIZE, TILE_SIZE, LIGHTGRAY);
            }
        }
    }

    for (const auto& drop : powerDrops) {
        if (!drop.collected) {
            int cx = drop.col * TILE_SIZE + TILE_SIZE / 2;
            int cy = drop.row * TILE_SIZE + TILE_SIZE / 2;
            Color col = (drop.kind == PowerKind::SPEED) ? LIME : ORANGE;
            DrawCircle(cx, cy, 12, col);
            DrawCircleLines(cx, cy, 12, BLACK);
        }
    }
}
