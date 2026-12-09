#include "level.h"

void Level_Init(Level *level)
{
    level->waterTexture = LoadTexture(
        "assets/map/water.png"
    );

    level->islandTextures[0] = LoadTexture(
        "assets/map/island1.png"
    );

    level->islandTextures[1] = LoadTexture(
        "assets/map/island2.png"
    );

    level->islandTextures[2] = LoadTexture(
        "assets/map/island3.png"
    );

    aiv_vector_init(&level->islands, sizeof(Island));

    for (int i = 0; i < ISLAND_POOL_SIZE; i++)
    {
        Island island = {0};

        aiv_vector_add(&level->islands, &island);
    }

    level->scrollOffset = 0.0f;
    level->spawnTimer = ISLAND_SPAWN_INTERVAL;
}

static void Level_SpawnIsland(Level *level)
{
    for (size_t i = 0; i < level->islands.count; i++)
    {
        Island *island =
            aiv_vector_at(&level->islands, i);

        if (island->active)
            continue;

        island->type = GetRandomValue(
            0,
            ISLAND_TYPE_COUNT - 1
        );

        Texture2D texture =
            level->islandTextures[island->type];

        island->position = (Vector2){
            (float)GetRandomValue(
                0,
                SCREEN_WIDTH - texture.width
            ),
            -(float)texture.height
        };

        island->active = true;

        return;
    }
}

void Level_Update(Level *level, float deltaTime)
{
    // Water scrolling
    level->scrollOffset +=
        LEVEL_SCROLL_SPEED * deltaTime;

    if (level->waterTexture.height > 0)
    {
        while (level->scrollOffset >=
               level->waterTexture.height)
        {
            level->scrollOffset -=
                level->waterTexture.height;
        }
    }

    // Island spawning
    level->spawnTimer += deltaTime;

    if (level->spawnTimer >= ISLAND_SPAWN_INTERVAL)
    {
        level->spawnTimer -= ISLAND_SPAWN_INTERVAL;

        Level_SpawnIsland(level);
    }

    // Island movement
    for (size_t i = 0; i < level->islands.count; i++)
    {
        Island *island =
            aiv_vector_at(&level->islands, i);

        if (!island->active)
            continue;

        island->position.y +=
            LEVEL_SCROLL_SPEED * deltaTime;

        if (island->position.y >= PLAY_AREA_HEIGHT)
        {
            island->active = false;
        }
    }
}

void Level_Draw(Level *level)
{
    int tileWidth = level->waterTexture.width;
    int tileHeight = level->waterTexture.height;

    // Draw water tiles
    if (tileWidth > 0 && tileHeight > 0)
    {
        for (int y = -tileHeight;
             y < PLAY_AREA_HEIGHT;
             y += tileHeight)
        {
            for (int x = 0;
                 x < SCREEN_WIDTH;
                 x += tileWidth)
            {
                Vector2 position = {
                    (float)x,
                    (float)y + level->scrollOffset
                };

                DrawTextureV(
                    level->waterTexture,
                    position,
                    WHITE
                );
            }
        }
    }

    // Draw active islands
    for (size_t i = 0; i < level->islands.count; i++)
    {
        Island *island =
            aiv_vector_at(&level->islands, i);

        if (!island->active)
            continue;

        DrawTextureV(
            level->islandTextures[island->type],
            island->position,
            WHITE
        );
    }
}

void Level_Destroy(Level *level)
{
    UnloadTexture(level->waterTexture);

    for (int i = 0; i < ISLAND_TYPE_COUNT; i++)
    {
        UnloadTexture(level->islandTextures[i]);
    }

    aiv_vector_destroy(&level->islands);
}
