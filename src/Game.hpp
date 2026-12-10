#pragma once
#include "raylib.h"
#include "Map.hpp"
#include "Player.hpp"
#include <vector>

struct BombState { int row, col; float timer; int range; bool active; };
struct BlastTile { int row, col; float timer; };

class Game {
public:
    Game();
    void Init();
    void Run();

private:
    Map map;
    Player player;
    BombState bomb;
    std::vector<BlastTile> blasts;

    void Update(float dt);
    void DetonateBomb();
    void Draw();
};
