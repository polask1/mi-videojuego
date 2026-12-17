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
    ~Game();
    void Init();
    void Run();

private:
    Map map;
    Player player;
    BombState bomb;
    std::vector<BlastTile> blasts;
    Music bgm;
    bool hasMusic;

    Texture2D bombTex;
    bool hasBombTex;
    
    Sound explosionSound;
    bool hasExplosionSound;

    void Update(float dt);
    void DetonateBomb();
    void Draw();
};
