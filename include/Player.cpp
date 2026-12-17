#include "Player.hpp"

Player::Player(int r, int c)
    : row(r), col(c), speedLevel(0), blastRange(2),
      facing(FacingDir::RIGHT), facingRight(true), hasSprite(false), moveCooldown(0.0f) {
    sprite = {0};
}

Player::~Player() {
    if (hasSprite) UnloadTexture(sprite);
}

void Player::LoadSprite(const char* path) {
    if (hasSprite) { UnloadTexture(sprite); hasSprite = false; }
    if (FileExists(path)) {
        sprite = LoadTexture(path);
        hasSprite = (sprite.id > 0);
    }
}

void Player::Update(float dt, const Map& map, bool bombBlock) {
    if (moveCooldown > 0.0f) moveCooldown -= dt;
    int nr = row, nc = col;
    bool move = false;

    if (IsKeyDown(KEY_UP)) { facing = FacingDir::UP; nr--; move = true; }
    else if (IsKeyDown(KEY_DOWN)) { facing = FacingDir::DOWN; nr++; move = true; }
    else if (IsKeyDown(KEY_LEFT)) { facing = FacingDir::LEFT; facingRight = false; nc--; move = true; }
    else if (IsKeyDown(KEY_RIGHT)) { facing = FacingDir::RIGHT; facingRight = true; nc++; move = true; }

    float delay = 0.16f - (speedLevel * 0.03f);
    if (delay < 0.06f) delay = 0.06f;

    bool blocked = (bombBlock && (nr != row || nc != col));
    if (move && moveCooldown <= 0.0f && !blocked && map.IsWalkable(nr, nc)) {
        row = nr; col = nc; moveCooldown = delay;
    }
}

void Player::ApplyPower(PowerKind kind) {
    if (kind == PowerKind::SPEED) speedLevel++;
    else if (kind == PowerKind::RANGE) blastRange++;
}

void Player::Draw(int tileSize) const {
    float x = static_cast<float>(col * tileSize);
    float y = static_cast<float>(row * tileSize);
    float s = static_cast<float>(tileSize);

    if (hasSprite) {
        float w = facingRight ? static_cast<float>(sprite.width) : -static_cast<float>(sprite.width);
        Rectangle src = {0.0f, 0.0f, w, static_cast<float>(sprite.height)};
        Rectangle dst = {x + 4.0f, y + 4.0f, s - 8.0f, s - 8.0f};
        DrawTexturePro(sprite, src, dst, {0.0f, 0.0f}, 0.0f, WHITE);
    } else {
        float cx = x + s * 0.5f, cy = y + s * 0.5f;
        DrawCircle(static_cast<int>(cx), static_cast<int>(cy), s * 0.36f, PINK);
        DrawCircleLines(static_cast<int>(cx), static_cast<int>(cy), s * 0.36f, MAROON);
        float ox = facingRight ? 7.0f : -7.0f;
        DrawCircle(static_cast<int>(cx + ox), static_cast<int>(cy - 3.0f), 4.0f, BLACK);
    }
}
