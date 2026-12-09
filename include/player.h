#ifndef PLAYER_H
#define PLAYER_H

#include <stdbool.h>
#include "raylib.h"

typedef struct
{
    Vector2 position;

    float speed;
    float width;
    float height;

    Texture2D texture;

    int currentFrame;
    float animationTimer;

    int energy;
    int lives;
    int score;

    float respawnTimer;

} Player;

void Player_Init(Player *player);
void Player_Update(Player *player, float deltaTime);
void Player_Draw(const Player *player);
void Player_Destroy(Player *player);

void Player_TakeDamage(Player *player, int damage);

bool Player_CanControl(const Player *player);
bool Player_IsGameOver(const Player *player);

#endif
