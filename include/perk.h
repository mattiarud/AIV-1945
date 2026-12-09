#ifndef PERK_H
#define PERK_H

#include <stdbool.h>
#include "raylib.h"
#include "aiv_vector.h"
#include "player.h"

typedef struct
{
    Vector2 position;
    bool active;

} Perk;

typedef struct
{
    aiv_vector_t perks;
    Texture2D texture;
    float spawnTimer;

} PerkPool;

void PerkPool_Init(PerkPool *pool);

void PerkPool_Update(
    PerkPool *pool,
    Player *player,
    float deltaTime
);

void PerkPool_Draw(PerkPool *pool);
void PerkPool_Destroy(PerkPool *pool);

#endif