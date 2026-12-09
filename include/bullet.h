#ifndef BULLET_H
#define BULLET_H

#include <stdbool.h>
#include "raylib.h"
#include "aiv_vector.h"

typedef struct
{
    Vector2 position;
    Vector2 velocity;
    bool active;
} Bullet;

typedef struct
{
    aiv_vector_t bullets;
    Texture2D texture;
    float cooldown;
} BulletPool;

void BulletPool_Init(BulletPool *pool);
bool BulletPool_Spawn(BulletPool *pool, Vector2 position);
void BulletPool_Update(BulletPool *pool, float deltaTime);
void BulletPool_Draw(BulletPool *pool);
void BulletPool_Destroy(BulletPool *pool);

void BulletPool_InitData(BulletPool *pool);
void BulletPool_DestroyData(BulletPool *pool);

void BulletPool_InitEnemy(BulletPool *pool);

bool BulletPool_SpawnWithVelocity(
    BulletPool *pool,
    Vector2 position,
    Vector2 velocity
);

#endif
