#include "Game.hpp"

Game::Game() : player(1, 1) { bomb = {0, 0, 0.0f, 2, false}; }

void Game::Init() {
    InitWindow(Map::COLS * Map::TILE_SIZE, Map::ROWS * Map::TILE_SIZE, "Ice Cream Bomberman");
    SetTargetFPS(60);
    map.Reset();
    player = Player(1, 1);
    player.LoadSprite("assets/player.png");
    bomb = {0, 0, 0.0f, 2, false};
    blasts.clear();
}

void Game::DetonateBomb() {
    blasts.push_back({bomb.row, bomb.col, 0.35f});
    int dirs[4][2] = {{-1,0},{1,0},{0,-1},{0,1}};
    for (int d = 0; d < 4; d++) {
        for (int step = 1; step <= bomb.range; step++) {
            int tr = bomb.row + dirs[d][0] * step;
            int tc = bomb.col + dirs[d][1] * step;
            if (tr < 0 || tr >= Map::ROWS || tc < 0 || tc >= Map::COLS) break;
            if (map.IsSolidWall(tr, tc)) break;
            blasts.push_back({tr, tc, 0.35f});
            if (map.BreakTile(tr, tc)) break;
        }
    }
}

void Game::Update(float dt) {
    if (IsKeyPressed(KEY_SPACE) && !bomb.active) {
        bomb = {player.row, player.col, 1.8f, player.blastRange, true};
    }
    bool bombBlock = false;
    if (bomb.active) {
        int tr = player.row, tc = player.col;
        if (IsKeyDown(KEY_UP)) tr--;
        else if (IsKeyDown(KEY_DOWN)) tr++;
        else if (IsKeyDown(KEY_LEFT)) tc--;
        else if (IsKeyDown(KEY_RIGHT)) tc++;
        bombBlock = (tr == bomb.row && tc == bomb.col);
    }
    player.Update(dt, map, bombBlock);
    PowerKind picked = map.CollectPowerAt(player.row, player.col);
    if (picked != PowerKind::NONE) player.ApplyPower(picked);

    if (bomb.active) {
        bomb.timer -= dt;
        if (bomb.timer <= 0.0f) { bomb.active = false; DetonateBomb(); }
    }
    for (int i = static_cast<int>(blasts.size()) - 1; i >= 0; i--) {
        blasts[i].timer -= dt;
        if (blasts[i].timer <= 0.0f) blasts.erase(blasts.begin() + i);
    }
}

void Game::Draw() {
    BeginDrawing();
    ClearBackground(RAYWHITE);
    map.Draw();
    if (bomb.active) {
        int bx = bomb.col * Map::TILE_SIZE + Map::TILE_SIZE / 2;
        int by = bomb.row * Map::TILE_SIZE + Map::TILE_SIZE / 2;
        DrawCircle(bx, by, 16, PURPLE);
        DrawCircleLines(bx, by, 16, BLACK);
    }
    for (const auto& b : blasts) {
        DrawRectangle(b.col * Map::TILE_SIZE + 4, b.row * Map::TILE_SIZE + 4,
                      Map::TILE_SIZE - 8, Map::TILE_SIZE - 8, YELLOW);
    }
    player.Draw(Map::TILE_SIZE);
    DrawText(TextFormat("Flechas: Mover | ESPACIO: Bomba | Vel +%d | Alcance %d",
             player.speedLevel, player.blastRange), 10, 10, 15, BLACK);
    EndDrawing();
}

void Game::Run() {
    Init();
    while (!WindowShouldClose()) { Update(GetFrameTime()); Draw(); }
    CloseWindow();
}
