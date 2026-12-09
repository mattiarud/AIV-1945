#ifndef EXPLOSION_H
#define EXPLOSION_H

#include <stdbool.h>
#include "raylib.h"
#include "aiv_vector.h"

typedef enum
{
    EXPLOSION_ENEMY,
    EXPLOSION_PLAYER

} ExplosionType;

typedef struct
{
    Vector2 position;

    ExplosionType type;

    bool active;
    int currentFrame;
    float animationTimer;

} Explosion;

typedef struct
{
    aiv_vector_t explosions;

    Texture2D enemyTexture;
    Texture2D playerTexture;

} ExplosionPool;

void ExplosionPool_Init(ExplosionPool *pool);

bool ExplosionPool_Spawn(
    ExplosionPool *pool,
    Vector2 position,
    ExplosionType type
);

void ExplosionPool_Update(
    ExplosionPool *pool,
    float deltaTime
);

void ExplosionPool_Draw(ExplosionPool *pool);

void ExplosionPool_Destroy(ExplosionPool *pool);

#endif
