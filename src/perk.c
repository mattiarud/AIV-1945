#include "perk.h"
#include "config.h"

void PerkPool_Init(PerkPool *pool)
{
    aiv_vector_init(&pool->perks, sizeof(Perk));

    for (int i = 0; i < PERK_POOL_SIZE; i++)
    {
        Perk perk = {0};

        aiv_vector_add(&pool->perks, &perk);
    }

    pool->texture = LoadTexture(
        "assets/ui/life.png"
    );

    pool->spawnTimer = 0.0f;
}

static void PerkPool_Spawn(PerkPool *pool)
{
    for (size_t i = 0; i < pool->perks.count; i++)
    {
        Perk *perk = aiv_vector_at(&pool->perks, i);

        if (perk->active)
            continue;

        perk->position = (Vector2){
            (float)GetRandomValue(
                0,
                SCREEN_WIDTH - PERK_SIZE
            ),
            -(float)PERK_SIZE
        };

        perk->active = true;

        return;
    }
}

void PerkPool_Update(
    PerkPool *pool,
    Player *player,
    float deltaTime
)
{
    pool->spawnTimer += deltaTime;

    if (pool->spawnTimer >= PERK_SPAWN_INTERVAL)
    {
        pool->spawnTimer -= PERK_SPAWN_INTERVAL;

        PerkPool_Spawn(pool);
    }

    Rectangle playerRect = {
        player->position.x,
        player->position.y,
        player->width,
        player->height
    };

    for (size_t i = 0; i < pool->perks.count; i++)
    {
        Perk *perk = aiv_vector_at(&pool->perks, i);

        if (!perk->active)
            continue;

        perk->position.y += PERK_SPEED * deltaTime;

        if (perk->position.y >= PLAY_AREA_HEIGHT)
        {
            perk->active = false;

            continue;
        }

        Rectangle perkRect = {
            perk->position.x,
            perk->position.y,
            PERK_SIZE,
            PERK_SIZE
        };

        if (Player_CanControl(player) &&
            player->lives < PLAYER_MAX_LIVES &&
            CheckCollisionRecs(playerRect, perkRect))
        {
            player->lives++;

            perk->active = false;
        }
    }
}

void PerkPool_Draw(PerkPool *pool)
{
    for (size_t i = 0; i < pool->perks.count; i++)
    {
        Perk *perk = aiv_vector_at(&pool->perks, i);

        if (!perk->active)
            continue;

        DrawRectangle(
            (int)perk->position.x,
            (int)perk->position.y,
            PERK_SIZE,
            PERK_SIZE,
            Fade(GREEN, 0.3f)
        );

        DrawTextureV(
            pool->texture,
            perk->position,
            WHITE
        );

        DrawRectangleLines(
            (int)perk->position.x,
            (int)perk->position.y,
            PERK_SIZE,
            PERK_SIZE,
            LIME
        );

        DrawText(
            "+1",
            (int)perk->position.x + 8,
            (int)perk->position.y - 14,
            14,
            LIME
        );
    }
}

void PerkPool_Destroy(PerkPool *pool)
{
    UnloadTexture(pool->texture);

    aiv_vector_destroy(&pool->perks);
}
