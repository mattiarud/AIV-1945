#include "bullet.h"
#include "config.h"

void BulletPool_InitData(BulletPool *pool)
{
    aiv_vector_init(&pool->bullets, sizeof(Bullet));

    for (int i = 0; i < BULLET_POOL_SIZE; i++)
    {
        Bullet bullet = {0};

        aiv_vector_add(&pool->bullets, &bullet);
    }

    pool->texture = (Texture2D){0};
    pool->texture.width = 32;
    pool->texture.height = 32;

    pool->cooldown = 0.0f;
}

void BulletPool_Init(BulletPool *pool)
{
    BulletPool_InitData(pool);

    pool->texture = LoadTexture(
        "assets/player/bullet.png"
    );
}

void BulletPool_InitEnemy(BulletPool *pool)
{
    BulletPool_InitData(pool);

    pool->texture = LoadTexture(
        "assets/enemy/enemybullet1.png"
    );
}

bool BulletPool_SpawnWithVelocity(
    BulletPool *pool,
    Vector2 position,
    Vector2 velocity
)
{
    if (pool->cooldown > 0.0f)
        return false;

    for (size_t i = 0; i < pool->bullets.count; i++)
    {
        Bullet *bullet = aiv_vector_at(&pool->bullets, i);

        if (!bullet->active)
        {
            bullet->position = position;
            bullet->velocity = velocity;
            bullet->active = true;

            pool->cooldown = BULLET_COOLDOWN;

            return true;
        }
    }

    return false;
}

bool BulletPool_Spawn(BulletPool *pool, Vector2 position)
{
    Vector2 velocity = {0.0f, -BULLET_SPEED};

    return BulletPool_SpawnWithVelocity(
        pool,
        position,
        velocity
    );
}

void BulletPool_Update(BulletPool *pool, float deltaTime)
{
    if (pool->cooldown > 0.0f)
        pool->cooldown -= deltaTime;

    for (size_t i = 0; i < pool->bullets.count; i++)
    {
        Bullet *bullet = aiv_vector_at(&pool->bullets, i);

        if (!bullet->active)
            continue;

        bullet->position.x +=
            bullet->velocity.x * deltaTime;

        bullet->position.y +=
            bullet->velocity.y * deltaTime;

        if (bullet->position.y + pool->texture.height < 0 ||
            bullet->position.y >= PLAY_AREA_HEIGHT ||
            bullet->position.x + pool->texture.width < 0 ||
            bullet->position.x >= SCREEN_WIDTH)
        {
            bullet->active = false;
        }
    }
}

void BulletPool_Draw(BulletPool *pool)
{
    for (size_t i = 0; i < pool->bullets.count; i++)
    {
        Bullet *bullet = aiv_vector_at(&pool->bullets, i);

        if (bullet->active)
        {
            DrawTextureV(
                pool->texture,
                bullet->position,
                WHITE
            );
        }
    }
}

void BulletPool_DestroyData(BulletPool *pool)
{
    aiv_vector_destroy(&pool->bullets);
}

void BulletPool_Destroy(BulletPool *pool)
{
    UnloadTexture(pool->texture);

    BulletPool_DestroyData(pool);
}
