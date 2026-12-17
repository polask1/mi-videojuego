#include "Game.hpp"

// Inicializa el jugador, la bomba y los estados de música, textura y sonido
Game::Game()
    : player(1, 1),
      hasMusic(false),
      bombTex{0},
      hasBombTex(false),
      explosionSound{0},
      hasExplosionSound(false) {
    bomb = {0, 0, 0.0f, 2, false};
    bgm = {0};
}

// Libera música, sonido de explosión, textura de bomba y dispositivo de audio
Game::~Game() {
    if (hasMusic) {
        StopMusicStream(bgm);
        UnloadMusicStream(bgm);
    }
    if (hasExplosionSound) {
        UnloadSound(explosionSound);
    }
    if (hasBombTex) {
        UnloadTexture(bombTex);
    }
    if (IsAudioDeviceReady()) {
        CloseAudioDevice();
    }
}

// Configura la ventana y carga música, sonido de explosión, jugador y sprite de bomba
void Game::Init() {
    InitWindow(Map::COLS * Map::TILE_SIZE, Map::ROWS * Map::TILE_SIZE, "Ice Cream Bomberman");
    SetTargetFPS(60);

    InitAudioDevice();
    if (FileExists("assets/audio/audio.mp3")) {
        bgm = LoadMusicStream("assets/audio/audio.mp3");
        bgm.looping = true;
        hasMusic = (bgm.stream.buffer != nullptr);
        if (hasMusic) PlayMusicStream(bgm);
        SetMusicVolume(bgm, 0.25f);
    }

    if (FileExists("assets/audio/debris-crash.mp3")) {
        explosionSound = LoadSound("assets/audio/debris-crash.mp3");
        hasExplosionSound = (explosionSound.stream.buffer != nullptr);
    }

    map.Reset();
    player = Player(1, 1);
    player.LoadSprite("assets/sprites/player.png");

    if (FileExists("assets/sprites/bomb.gif")) {
        bombTex = LoadTexture("assets/sprites/bomb.gif");
        hasBombTex = (bombTex.id > 0);
    }

    bomb = {0, 0, 0.0f, 2, false};
    blasts.clear();
}

// Detona la bomba en cruz y reproduce el sonido de explosión
void Game::DetonateBomb() {
    if (hasExplosionSound) {
        PlaySound(explosionSound);
    }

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

// Actualiza música, controles, jugador, temporizador de bomba y explosiones
void Game::Update(float dt) {
    if (hasMusic) {
        UpdateMusicStream(bgm);
    }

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

// Dibuja mapa, bomba (sprite o círculo), explosiones, jugador y texto informativo
void Game::Draw() {
    BeginDrawing();
    ClearBackground(RAYWHITE);
    map.Draw();

    if (bomb.active) {
        if (hasBombTex) {
            float x = static_cast<float>(bomb.col * Map::TILE_SIZE);
            float y = static_cast<float>(bomb.row * Map::TILE_SIZE);
            float s = static_cast<float>(Map::TILE_SIZE);
            Rectangle src = {0.0f, 0.0f, static_cast<float>(bombTex.width), static_cast<float>(bombTex.height)};
            Rectangle dst = {x + 4.0f, y + 4.0f, s - 8.0f, s - 8.0f};
            DrawTexturePro(bombTex, src, dst, {0.0f, 0.0f}, 0.0f, WHITE);
        } else {
            int bx = bomb.col * Map::TILE_SIZE + Map::TILE_SIZE / 2;
            int by = bomb.row * Map::TILE_SIZE + Map::TILE_SIZE / 2;
            DrawCircle(bx, by, 16, PURPLE);
            DrawCircleLines(bx, by, 16, BLACK);
        }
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

// Bucle principal del juego
void Game::Run() {
    Init();
    while (!WindowShouldClose()) {
        Update(GetFrameTime());
        Draw();
    }
    CloseWindow();
}