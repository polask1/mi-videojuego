#pragma once
#include "raylib.h"
#include "Map.hpp"
#include "Player.hpp"
#include <vector>

enum class GameState {
    MENU,
    PLAYING
};

struct BombState {
    int row;
    int col;
    float timer;
    int range;
    bool active;
};

struct BlastTile {
    int row;
    int col;
    float timer;
};

class Game {
public:
    Game();
    ~Game();
    void Init();
    void Run();

private:
    GameState state;
    Map map;
    Player player;
    BombState bomb;
    std::vector<BlastTile> blasts;

    Texture2D logoTex;
    bool hasLogo;

    Music bgm;
    bool hasMusic;

    void Update(float dt);
    void UpdateMenu(float dt);
    void UpdatePlaying(float dt);
    void DetonateBomb();
    void Draw();
    void DrawMenu();
    void DrawBombLogo(int centerX, int centerY);
    void DrawPlaying();
};
