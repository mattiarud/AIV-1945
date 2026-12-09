#include "explosion.h"
#include "config.h"
#include "audio.h"

void ExplosionPool_Init(ExplosionPool *pool)
{
    aiv_vector_init(
        &pool->explosions,
        sizeof(Explosion));

    for (int i = 0; i < EXPLOSION_POOL_SIZE; i++)
    {
        Explosion explosion = {0};

        aiv_vector_add(
            &pool->explosions,
            &explosion);
    }

    pool->enemyTexture = LoadTexture(
        "assets/enemy/explosion1_strip6.png");

    pool->playerTexture = LoadTexture(
        "assets/player/explosion2_strip7.png");
}

bool ExplosionPool_Spawn(
    ExplosionPool *pool,
    Vector2 position,
    ExplosionType type)
{
    for (size_t i = 0; i < pool->explosions.count; i++)
    {
        Explosion *explosion =
            aiv_vector_at(&pool->explosions, i);

        if (!explosion->active)
        {
            explosion->position = position;
            explosion->type = type;
            explosion->currentFrame = 0;
            explosion->animationTimer = 0.0f;
            explosion->active = true;

            if (type == EXPLOSION_PLAYER)
            {
                Audio_PlayPlayerExplosion();
            }
            else
            {
                Audio_PlayEnemyExplosion();
            }

            return true;
        }
    }

    return false;
}

void ExplosionPool_Update(
    ExplosionPool *pool,
    float deltaTime)
{
    for (size_t i = 0; i < pool->explosions.count; i++)
    {
        Explosion *explosion =
            aiv_vector_at(&pool->explosions, i);

        if (!explosion->active)
            continue;

        int frameCount =
            explosion->type == EXPLOSION_PLAYER
                ? EXPLOSION_PLAYER_FRAMES
                : EXPLOSION_ENEMY_FRAMES;

        explosion->animationTimer += deltaTime;

        while (explosion->animationTimer >=
               EXPLOSION_FRAME_TIME)
        {
            explosion->animationTimer -=
                EXPLOSION_FRAME_TIME;

            explosion->currentFrame++;

            if (explosion->currentFrame >= frameCount)
            {
                explosion->active = false;
                break;
            }
        }
    }
}

void ExplosionPool_Draw(ExplosionPool *pool)
{
    for (size_t i = 0; i < pool->explosions.count; i++)
    {
        Explosion *explosion =
            aiv_vector_at(&pool->explosions, i);

        if (!explosion->active)
            continue;

        bool isPlayer =
            explosion->type == EXPLOSION_PLAYER;

        Texture2D texture = isPlayer
                                ? pool->playerTexture
                                : pool->enemyTexture;

        float size = isPlayer
                         ? EXPLOSION_PLAYER_SIZE
                         : EXPLOSION_ENEMY_SIZE;

        Rectangle source = {
            explosion->currentFrame * size,
            0.0f,
            size,
            size};

        DrawTextureRec(
            texture,
            source,
            explosion->position,
            WHITE);
    }
}

void ExplosionPool_Destroy(ExplosionPool *pool)
{
    UnloadTexture(pool->enemyTexture);
    UnloadTexture(pool->playerTexture);

    aiv_vector_destroy(&pool->explosions);
}
