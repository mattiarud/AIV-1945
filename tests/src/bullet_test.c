#define CLOVE_SUITE_NAME BulletSuite

#include "clove-unit.h"
#include "bullet.h"
#include "config.h"

CLOVE_TEST(PoolInitialization)
{
    BulletPool pool;
    BulletPool_InitData(&pool);

    CLOVE_SIZET_EQ(BULLET_POOL_SIZE, pool.bullets.count);

    for (size_t i = 0; i < pool.bullets.count; i++)
    {
        Bullet *bullet = aiv_vector_at(&pool.bullets, i);

        CLOVE_IS_FALSE(bullet->active);
    }

    BulletPool_DestroyData(&pool);
}

CLOVE_TEST(SpawnBullet)
{
    BulletPool pool;
    BulletPool_InitData(&pool);

    Vector2 position = {100.0f, 200.0f};

    CLOVE_IS_TRUE(BulletPool_Spawn(&pool, position));

    Bullet *bullet = aiv_vector_at(&pool.bullets, 0);

    CLOVE_IS_TRUE(bullet->active);
    CLOVE_FLOAT_EQ(100.0f, bullet->position.x);
    CLOVE_FLOAT_EQ(200.0f, bullet->position.y);

    BulletPool_DestroyData(&pool);
}

CLOVE_TEST(ShootingCooldown)
{
    BulletPool pool;
    BulletPool_InitData(&pool);

    Vector2 position = {100.0f, 200.0f};

    CLOVE_IS_TRUE(BulletPool_Spawn(&pool, position));
    CLOVE_IS_FALSE(BulletPool_Spawn(&pool, position));

    BulletPool_Update(&pool, BULLET_COOLDOWN);

    CLOVE_IS_TRUE(BulletPool_Spawn(&pool, position));

    BulletPool_DestroyData(&pool);
}

CLOVE_TEST(BulletMovement)
{
    BulletPool pool;
    BulletPool_InitData(&pool);

    Vector2 position = {100.0f, 400.0f};

    BulletPool_Spawn(&pool, position);
    BulletPool_Update(&pool, 0.5f);

    Bullet *bullet = aiv_vector_at(&pool.bullets, 0);

    CLOVE_FLOAT_EQ(
        400.0f - BULLET_SPEED * 0.5f,
        bullet->position.y
    );

    BulletPool_DestroyData(&pool);
}

CLOVE_TEST(BulletReuse)
{
    BulletPool pool;
    BulletPool_InitData(&pool);

    Vector2 position = {100.0f, 100.0f};

    BulletPool_Spawn(&pool, position);
    BulletPool_Update(&pool, 1.0f);

    Bullet *bullet = aiv_vector_at(&pool.bullets, 0);

    CLOVE_IS_FALSE(bullet->active);

    CLOVE_IS_TRUE(BulletPool_Spawn(&pool, position));
    CLOVE_IS_TRUE(bullet->active);

    CLOVE_SIZET_EQ(BULLET_POOL_SIZE, pool.bullets.count);

    BulletPool_DestroyData(&pool);
}

CLOVE_TEST(PoolFull)
{
    BulletPool pool;
    BulletPool_InitData(&pool);

    Vector2 position = {100.0f, 400.0f};

    for (int i = 0; i < BULLET_POOL_SIZE; i++)
    {
        pool.cooldown = 0.0f;

        CLOVE_IS_TRUE(BulletPool_Spawn(&pool, position));
    }

    pool.cooldown = 0.0f;

    CLOVE_IS_FALSE(BulletPool_Spawn(&pool, position));

    CLOVE_SIZET_EQ(BULLET_POOL_SIZE, pool.bullets.count);

    BulletPool_DestroyData(&pool);
}
