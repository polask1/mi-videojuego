#include "Game.hpp"

Game::Game()
    : state(GameState::MENU),
      player(1, 1),
      hasLogo(false),
      hasMusic(false) {
    bomb = {0, 0, 0.0f, 2, false};
    logoTex = {0};
    bgm = {0};
}

Game::~Game() {
    if (hasLogo) {
        UnloadTexture(logoTex);
    }
    if (hasMusic) {
        StopMusicStream(bgm);
        UnloadMusicStream(bgm);
    }
    if (IsAudioDeviceReady()) {
        CloseAudioDevice();
    }
}

void Game::Init() {
    InitWindow(Map::COLS * Map::TILE_SIZE, Map::ROWS * Map::TILE_SIZE, "Ice Cream Bomberman");
    SetTargetFPS(60);

    InitAudioDevice();
    if (IsAudioDeviceReady()) {
        const char* musicPath = FileExists("assets/music.ogg") ? "assets/music.ogg"
                              : (FileExists("assets/music.mp3") ? "assets/music.mp3"
                              : (FileExists("assets/music.wav") ? "assets/music.wav" : nullptr));
        if (musicPath != nullptr) {
            bgm = LoadMusicStream(musicPath);
            bgm.looping = true;
            hasMusic = (bgm.stream.buffer != nullptr);
            if (hasMusic) {
                PlayMusicStream(bgm);
            }
        }
    }

    if (FileExists("assets/logo.png")) {
        logoTex = LoadTexture("assets/logo.png");
        hasLogo = (logoTex.id > 0);
    }

    map.Reset();
    player = Player(1, 1);
    player.LoadSprite("assets/player.png");
    bomb = {0, 0, 0.0f, 2, false};
    blasts.clear();
    state = GameState::MENU;
}

void Game::UpdateMenu(float dt) {
    (void)dt;
    Rectangle playBtn = {
        static_cast<float>(GetScreenWidth()) * 0.5f - 100.0f,
        static_cast<float>(GetScreenHeight()) - 115.0f,
        200.0f,
        52.0f
    };

    bool clickedPlay = IsMouseButtonPressed(MOUSE_LEFT_BUTTON) &&
                       CheckCollisionPointRec(GetMousePosition(), playBtn);

    if (IsKeyPressed(KEY_ENTER) || clickedPlay) {
        map.Reset();
        player = Player(1, 1);
        player.LoadSprite("assets/player.png");
        bomb = {0, 0, 0.0f, 2, false};
        blasts.clear();
        state = GameState::PLAYING;
    }
}

void Game::UpdatePlaying(float dt) {
    if (IsKeyPressed(KEY_SPACE) && !bomb.active) {
        bomb = {player.row, player.col, 1.8f, player.blastRange, true};
    }

    bool bombBlock = false;
    if (bomb.active) {
        int tr = player.row;
        int tc = player.col;
        if (IsKeyDown(KEY_UP)) tr--;
        else if (IsKeyDown(KEY_DOWN)) tr++;
        else if (IsKeyDown(KEY_LEFT)) tc--;
        else if (IsKeyDown(KEY_RIGHT)) tc++;
        bombBlock = (tr == bomb.row && tc == bomb.col);
    }

    player.Update(dt, map, bombBlock);

    PowerKind picked = map.CollectPowerAt(player.row, player.col);
    if (picked != PowerKind::NONE) {
        player.ApplyPower(picked);
    }

    if (bomb.active) {
        bomb.timer -= dt;
        if (bomb.timer <= 0.0f) {
            bomb.active = false;
            DetonateBomb();
        }
    }

    for (int i = static_cast<int>(blasts.size()) - 1; i >= 0; i--) {
        blasts[i].timer -= dt;
        if (blasts[i].timer <= 0.0f) {
            blasts.erase(blasts.begin() + i);
        }
    }
}

void Game::Update(float dt) {
    if (hasMusic) {
        UpdateMusicStream(bgm);
    }

    if (state == GameState::MENU) {
        UpdateMenu(dt);
    } else {
        UpdatePlaying(dt);
    }
}

void Game::DetonateBomb() {
    blasts.push_back({bomb.row, bomb.col, 0.35f});
    int dirs[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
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

void Game::DrawBombLogo(int centerX, int centerY) {
    if (hasLogo) {
        float targetW = 140.0f;
        float scale = targetW / static_cast<float>(logoTex.width);
        float targetH = static_cast<float>(logoTex.height) * scale;
        Rectangle src = {0.0f, 0.0f, static_cast<float>(logoTex.width), static_cast<float>(logoTex.height)};
        Rectangle dst = {static_cast<float>(centerX) - targetW * 0.5f,
                         static_cast<float>(centerY) - targetH * 0.5f,
                         targetW, targetH};
        DrawTexturePro(logoTex, src, dst, {0.0f, 0.0f}, 0.0f, WHITE);
        return;
    }

    // Logo en forma de bomba + detalle de helado si no hay assets/logo.png
    DrawCircle(centerX, centerY + 8, 44, DARKPURPLE);
    DrawCircleLines(centerX, centerY + 8, 44, BLACK);
    // Brillo de bomba
    DrawCircle(centerX - 15, centerY - 6, 9, SKYBLUE);
    // Cobertura/crema superior del logo
    DrawCircle(centerX, centerY - 34, 16, PINK);
    DrawCircleLines(centerX, centerY - 34, 16, MAROON);
    // Mecha y chispa
    DrawLineEx({static_cast<float>(centerX + 24), static_cast<float>(centerY - 24)},
               {static_cast<float>(centerX + 42), static_cast<float>(centerY - 42)}, 5.0f, BROWN);
    DrawCircle(centerX + 45, centerY - 45, 7, YELLOW);
    DrawCircle(centerX + 45, centerY - 45, 4, ORANGE);
}

void Game::DrawMenu() {
    int w = GetScreenWidth();
    int h = GetScreenHeight();

    ClearBackground(Color{225, 245, 254, 255});

    DrawBombLogo(w / 2, 105);

    const char* title = "ICE CREAM BOMBERMAN";
    int titleW = MeasureText(title, 34);
    DrawText(title, (w - titleW) / 2, 165, 34, DARKBLUE);

    // Resumen rápido del juego
    int boxX = 90;
    int boxY = 215;
    int boxW = w - 180;
    int boxH = 175;
    DrawRectangle(boxX, boxY, boxW, boxH, WHITE);
    DrawRectangleLines(boxX, boxY, boxW, boxH, SKYBLUE);

    DrawText("RESUMEN DEL JUEGO:", boxX + 20, boxY + 14, 20, MAROON);
    DrawText("- Rompe bloques de hielo en cruz usando bombas.", boxX + 20, boxY + 46, 17, DARKGRAY);
    DrawText("- Descubre items ocultos: Verde = Velocidad, Naranja = Alcance.", boxX + 20, boxY + 74, 17, DARKGRAY);
    DrawText("- Flechas: Mover y cambiar direccion  |  ESPACIO: Poner bomba.", boxX + 20, boxY + 102, 17, DARKGRAY);
    DrawText(hasMusic ? "- Musica: Activa" : "- Musica: Pon assets/music.ogg (o .mp3/.wav)",
             boxX + 20, boxY + 130, 17, DARKGRAY);

    // Botón PLAY
    Rectangle playBtn = {
        static_cast<float>(w) * 0.5f - 100.0f,
        static_cast<float>(h) - 115.0f,
        200.0f,
        52.0f
    };
    bool hover = CheckCollisionPointRec(GetMousePosition(), playBtn);
    DrawRectangleRec(playBtn, hover ? LIME : GREEN);
    DrawRectangleLinesEx(playBtn, 2.0f, DARKGREEN);

    const char* playLabel = "PLAY";
    int playW = MeasureText(playLabel, 26);
    DrawText(playLabel, static_cast<int>(playBtn.x) + (200 - playW) / 2,
             static_cast<int>(playBtn.y) + 13, 26, WHITE);

    const char* hint = "Presiona ENTER o haz clic en PLAY";
    int hintW = MeasureText(hint, 16);
    DrawText(hint, (w - hintW) / 2, h - 52, 16, DARKBLUE);
}

void Game::DrawPlaying() {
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
}

void Game::Draw() {
    BeginDrawing();
    if (state == GameState::MENU) {
        DrawMenu();
    } else {
        DrawPlaying();
    }
    EndDrawing();
}

void Game::Run() {
    Init();
    while (!WindowShouldClose()) {
        Update(GetFrameTime());
        Draw();
    }
    CloseWindow();
}
