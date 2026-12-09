#include "player.h"
#include "config.h"
#include "raymath.h"

static void Player_ResetPosition(Player *player)
{
    player->position = (Vector2){
        (SCREEN_WIDTH - player->width) / 2.0f,
        PLAY_AREA_HEIGHT - player->height - 20.0f};
}

void Player_Init(Player *player)
{
    player->width = PLAYER_WIDTH;
    player->height = PLAYER_HEIGHT;
    player->speed = PLAYER_SPEED;

    Player_ResetPosition(player);

    player->texture = LoadTexture(
        "assets/player/myplane_strip3.png");

    player->currentFrame = 0;
    player->animationTimer = 0.0f;

    player->energy = PLAYER_MAX_ENERGY;
    player->lives = PLAYER_START_LIVES;
    player->score = 0;

    player->respawnTimer = 0.0f;
}

bool Player_IsGameOver(const Player *player)
{
    return player->lives <= 0;
}

bool Player_CanControl(const Player *player)
{
    return !Player_IsGameOver(player) &&
           player->respawnTimer <= 0.0f;
}

void Player_TakeDamage(Player *player, int damage)
{
    if (!Player_CanControl(player) || damage <= 0)
        return;

    player->energy -= damage;

    if (player->energy <= 0)
    {
        player->energy = 0;
        player->lives--;

        if (!Player_IsGameOver(player))
        {
            player->energy = PLAYER_MAX_ENERGY;
            player->respawnTimer = PLAYER_RESPAWN_TIME;

            Player_ResetPosition(player);
        }
    }
}

void Player_Update(Player *player, float deltaTime)
{
    if (Player_IsGameOver(player))
        return;

    // Propeller animation
    player->animationTimer += deltaTime;

    while (player->animationTimer >= 0.05f)
    {
        player->animationTimer -= 0.05f;

        player->currentFrame =
            (player->currentFrame + 1) % 3;
    }

    // Respawn countdown
    if (player->respawnTimer > 0.0f)
    {
        player->respawnTimer -= deltaTime;

        if (player->respawnTimer < 0.0f)
            player->respawnTimer = 0.0f;

        return;
    }

    // Movement input
    Vector2 direction = {0.0f, 0.0f};

    if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))
        direction.y -= 1.0f;

    if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))
        direction.y += 1.0f;

    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))
        direction.x -= 1.0f;

    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT))
        direction.x += 1.0f;

    direction = Vector2Normalize(direction);

    player->position.x +=
        direction.x * player->speed * deltaTime;

    player->position.y +=
        direction.y * player->speed * deltaTime;

    player->position.x = Clamp(
        player->position.x,
        0.0f,
        SCREEN_WIDTH - player->width);

    player->position.y = Clamp(
        player->position.y,
        0.0f,
        PLAY_AREA_HEIGHT - player->height);
}

void Player_Draw(const Player *player)
{
    if (Player_IsGameOver(player))
        return;

    // Blinking during respawn
    if (player->respawnTimer > 0.0f)
    {
        int blinkFrame = (int)(player->respawnTimer /
                               PLAYER_BLINK_INTERVAL);

        if (blinkFrame % 2 == 0)
            return;
    }

    Rectangle source = {
        player->currentFrame * player->width,
        0.0f,
        player->width,
        player->height};

    DrawTextureRec(
        player->texture,
        source,
        player->position,
        WHITE);
}

void Player_Destroy(Player *player)
{
    UnloadTexture(player->texture);
}
