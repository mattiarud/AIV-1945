#ifndef LEVEL_H
#define LEVEL_H

#include <stdbool.h>
#include "raylib.h"
#include "aiv_vector.h"
#include "config.h"

typedef struct
{
    Vector2 position;
    int type;
    bool active;

} Island;

typedef struct
{
    Texture2D waterTexture;
    Texture2D islandTextures[ISLAND_TYPE_COUNT];

    aiv_vector_t islands;

    float scrollOffset;
    float spawnTimer;

} Level;

void Level_Init(Level *level);
void Level_Update(Level *level, float deltaTime);
void Level_Draw(Level *level);
void Level_Destroy(Level *level);

#endif
