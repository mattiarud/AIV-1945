#ifndef MENU_H
#define MENU_H

#include "raylib.h"

typedef struct
{
    Texture2D title;
    int selectedOption;

} Menu;

void Menu_Init(Menu *menu);
int Menu_Update(Menu *menu);
void Menu_Draw(const Menu *menu);
void Menu_Destroy(Menu *menu);

#endif