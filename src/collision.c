
#include "collision.h"
#include "config.h"

static Rectangle GetPlayerRect(const Player *player)
{
    return (Rectangle){
        player->position.x,
        player->position.y,
        player->width,
        player->height
    };
}

static Rectangle GetEnemyRect(const Enemy *enemy)
{
    return (Rectangle){
        enemy->position.x,
        enemy->position.y,
        ENEMY_WIDTH,
        ENEMY_HEIGHT
    };
}

static Rectangle GetBulletRect(
    const Bullet *bullet,
    const BulletPool *pool
)
{
    return (Rectangle){
        bullet->position.x,
        bullet->position.y,
        (float)pool->texture.width,
        (float)pool->texture.height
    };
}

static void DamagePlayer(
    Player *player,
    int damage,
    ExplosionPool *explosions
)
{
    int previousLives = player->lives;

    Vector2 previousPosition = player->position;

    Player_TakeDamage(player, damage);

    if (player->lives < previousLives)
    {
        ExplosionPool_Spawn(
            explosions,
            previousPosition,
            EXPLOSION_PLAYER
        );
    }
}

static void PlayerBulletsVsEnemies(
    Player *player,
    BulletPool *bullets,
    EnemyPool *enemies,
    ExplosionPool *explosions
)
{
    for (size_t i = 0; i < bullets->bullets.count; i++)
    {
        Bullet *bullet =
            aiv_vector_at(&bullets->bullets, i);

        if (!bullet->active)
            continue;

        for (size_t j = 0; j < enemies->enemies.count; j++)
        {
            Enemy *enemy =
                aiv_vector_at(&enemies->enemies, j);

            if (!enemy->active)
                continue;

            if (CheckCollisionRecs(
                GetBulletRect(bullet, bullets),
                GetEnemyRect(enemy)
            ))
            {
                bullet->active = false;
                enemy->active = false;

                player->score += ENEMY_SCORE;

                ExplosionPool_Spawn(
                    explosions,
                    enemy->position,
                    EXPLOSION_ENEMY
                );

                break;
            }
        }
    }
}

static void EnemyBulletsVsPlayer(
    Player *player,
    BulletPool *bullets,
    ExplosionPool *explosions
)
{
    for (size_t i = 0; i < bullets->bullets.count; i++)
    {
        if (!Player_CanControl(player))
            return;

        Bullet *bullet =
            aiv_vector_at(&bullets->bullets, i);

        if (!bullet->active)
            continue;

        if (CheckCollisionRecs(
            GetBulletRect(bullet, bullets),
            GetPlayerRect(player)
        ))
        {
            bullet->active = false;

            DamagePlayer(
                player,
                ENEMY_BULLET_DAMAGE,
                explosions
            );
        }
    }
}

static void EnemiesVsPlayer(
    Player *player,
    EnemyPool *enemies,
    ExplosionPool *explosions
)
{
    for (size_t i = 0; i < enemies->enemies.count; i++)
    {
        if (!Player_CanControl(player))
            return;

        Enemy *enemy =
            aiv_vector_at(&enemies->enemies, i);

        if (!enemy->active)
            continue;

        if (CheckCollisionRecs(
            GetEnemyRect(enemy),
            GetPlayerRect(player)
        ))
        {
            enemy->active = false;

            ExplosionPool_Spawn(
                explosions,
                enemy->position,
                EXPLOSION_ENEMY
            );

            DamagePlayer(
                player,
                ENEMY_CONTACT_DAMAGE,
                explosions
            );
        }
    }
}

static void BulletsVsBullets(
    BulletPool *playerBullets,
    BulletPool *enemyBullets
)
{
    for (size_t i = 0; i < playerBullets->bullets.count; i++)
    {
        Bullet *playerBullet =
            aiv_vector_at(&playerBullets->bullets, i);

        if (!playerBullet->active)
            continue;

        for (size_t j = 0; j < enemyBullets->bullets.count; j++)
        {
            Bullet *enemyBullet =
                aiv_vector_at(&enemyBullets->bullets, j);

            if (!enemyBullet->active)
                continue;

            if (CheckCollisionRecs(
                GetBulletRect(playerBullet, playerBullets),
                GetBulletRect(enemyBullet, enemyBullets)
            ))
            {
                playerBullet->active = false;
                enemyBullet->active = false;

                break;
            }
        }
    }
}

void Collision_Update(
    Player *player,
    EnemyPool *enemies,
    BulletPool *playerBullets,
    BulletPool *enemyBullets,
    ExplosionPool *explosions
)
{
    BulletsVsBullets(
        playerBullets,
        enemyBullets
    );

    PlayerBulletsVsEnemies(
        player,
        playerBullets,
        enemies,
        explosions
    );

    EnemyBulletsVsPlayer(
        player,
        enemyBullets,
        explosions
    );

    EnemiesVsPlayer(
        player,
        enemies,
        explosions
    );
}
