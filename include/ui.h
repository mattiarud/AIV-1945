#ifndef UI_H
#define UI_H

#include "raylib.h"
#include "player.h"

typedef struct
{
    Texture2D lifeIcon;

} UI;

void UI_Init(UI *ui);
void UI_Draw(const UI *ui, const Player *player);
void UI_Destroy(UI *ui);

#endif