#include "enemy.h"
#include "audio.h"
void EnemyPool_Init(EnemyPool *pool)
{
    aiv_vector_init(&pool->enemies, sizeof(Enemy));

    for (int i = 0; i < ENEMY_POOL_SIZE; i++)
    {
        Enemy enemy = {0};

        aiv_vector_add(&pool->enemies, &enemy);
    }

    pool->textures[0] = LoadTexture(
        "assets/enemy/enemy1_strip3.png");

    pool->textures[1] = LoadTexture(
        "assets/enemy/enemy2_strip3.png");

    pool->textures[2] = LoadTexture(
        "assets/enemy/enemy3_strip3.png");

    pool->textures[3] = LoadTexture(
        "assets/enemy/enemy4_strip3.png");

    pool->spawnTimer = 0.0f;
}

bool EnemyPool_Spawn(
    EnemyPool *pool,
    Vector2 position,
    Vector2 velocity,
    int type)
{
    if (type < 0 || type >= ENEMY_TYPE_COUNT)
        return false;

    for (size_t i = 0; i < pool->enemies.count; i++)
    {
        Enemy *enemy = aiv_vector_at(&pool->enemies, i);

        if (!enemy->active)
        {
            enemy->position = position;
            enemy->velocity = velocity;
            enemy->type = type;
            enemy->active = true;

            enemy->currentFrame = 0;
            enemy->animationTimer = 0.0f;
            enemy->shootTimer = ENEMY_SHOOT_INTERVAL;

            return true;
        }
    }

    return false;
}

void EnemyPool_Update(
    EnemyPool *pool,
    BulletPool *enemyBullets,
    float deltaTime)
{
    // Automatic spawning
    pool->spawnTimer += deltaTime;

    if (pool->spawnTimer >= ENEMY_SPAWN_INTERVAL)
    {
        pool->spawnTimer -= ENEMY_SPAWN_INTERVAL;

        Vector2 position = {
            (float)GetRandomValue(
                0,
                SCREEN_WIDTH - (int)ENEMY_WIDTH),
            -ENEMY_HEIGHT};

        Vector2 velocity = {
            (float)GetRandomValue(-1, 1) * ENEMY_SPEED * 0.5f,

            ENEMY_SPEED};

        int type = GetRandomValue(
            0,
            ENEMY_TYPE_COUNT - 1);

        EnemyPool_Spawn(
            pool,
            position,
            velocity,
            type);
    }

    // Update active enemies
    for (size_t i = 0; i < pool->enemies.count; i++)
    {
        Enemy *enemy = aiv_vector_at(&pool->enemies, i);

        if (!enemy->active)
            continue;

        // Movement
        enemy->position.x +=
            enemy->velocity.x * deltaTime;

        enemy->position.y +=
            enemy->velocity.y * deltaTime;
        // Enemy shooting
        enemy->shootTimer -= deltaTime;

        if (enemy->shootTimer <= 0.0f)
        {
            Vector2 position = {
                enemy->position.x + ENEMY_WIDTH / 2.0f - enemyBullets->texture.width / 2.0f,

                enemy->position.y + ENEMY_HEIGHT};

            Vector2 velocity = {
                0.0f,
                ENEMY_BULLET_SPEED};

            if (BulletPool_SpawnWithVelocity(
                    enemyBullets,
                    position,
                    velocity))
            {
                enemy->shootTimer = ENEMY_SHOOT_INTERVAL;

                Audio_PlayShoot();
            }
        }

        // Animation
        enemy->animationTimer += deltaTime;

        while (enemy->animationTimer >=
               ENEMY_ANIMATION_INTERVAL)
        {
            enemy->animationTimer -=
                ENEMY_ANIMATION_INTERVAL;

            enemy->currentFrame =
                (enemy->currentFrame + 1) % 3;
        }

        // Deactivate off-screen enemies
        if (enemy->position.y >= PLAY_AREA_HEIGHT ||
            enemy->position.x + ENEMY_WIDTH <= 0 ||
            enemy->position.x >= SCREEN_WIDTH)
        {
            enemy->active = false;
        }
    }
}

void EnemyPool_Draw(EnemyPool *pool)
{
    for (size_t i = 0; i < pool->enemies.count; i++)
    {
        Enemy *enemy = aiv_vector_at(&pool->enemies, i);

        if (!enemy->active)
            continue;

        Rectangle source = {
            enemy->currentFrame * ENEMY_WIDTH,
            0.0f,
            ENEMY_WIDTH,
            ENEMY_HEIGHT};

        // Flip only the blue enemy
        if (enemy->type == 3)
        {
            source.height = -ENEMY_HEIGHT;
        }

        DrawTextureRec(
            pool->textures[enemy->type],
            source,
            enemy->position,
            WHITE);
    }
}

void EnemyPool_Destroy(EnemyPool *pool)
{
    for (int i = 0; i < ENEMY_TYPE_COUNT; i++)
    {
        UnloadTexture(pool->textures[i]);
    }

    aiv_vector_destroy(&pool->enemies);
}
