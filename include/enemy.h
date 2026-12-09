#ifndef ENEMY_H
#define ENEMY_H

#include <stdbool.h>
#include "raylib.h"
#include "aiv_vector.h"
#include "config.h"

#include "bullet.h"

typedef struct
{
    Vector2 position;
    Vector2 velocity;

    bool active;
    int type;

    int currentFrame;
    float animationTimer;

    float shootTimer;

} Enemy;

typedef struct
{
    aiv_vector_t enemies;

    Texture2D textures[ENEMY_TYPE_COUNT];

    float spawnTimer;

} EnemyPool;

void EnemyPool_Init(EnemyPool *pool);

bool EnemyPool_Spawn(
    EnemyPool *pool,
    Vector2 position,
    Vector2 velocity,
    int type
);

void EnemyPool_Update(
    EnemyPool *pool,
    BulletPool *enemyBullets,
    float deltaTime
);

void EnemyPool_Draw(EnemyPool *pool);

void EnemyPool_Destroy(EnemyPool *pool);

#endif
