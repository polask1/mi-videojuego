#pragma once
#include "raylib.h"
#include "Map.hpp"

enum class FacingDir { LEFT, RIGHT, UP, DOWN };

class Player {
public:
    int row, col, speedLevel, blastRange;
    FacingDir facing;
    bool facingRight;

    Player(int r, int c);
    ~Player();
    void LoadSprite(const char* path);
    void Update(float dt, const Map& map, bool bombBlock);
    void ApplyPower(PowerKind kind);
    void Draw(int tileSize) const;

private:
    Texture2D sprite;
    bool hasSprite;
    float moveCooldown;
};
