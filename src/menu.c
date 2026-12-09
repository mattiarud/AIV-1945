#include "menu.h"
#include "config.h"

void Menu_Init(Menu *menu)
{
    menu->title = LoadTexture("assets/ui/Title.png");
    menu->selectedOption = 0;
}

int Menu_Update(Menu *menu)
{
    if (IsKeyPressed(KEY_UP) ||
        IsKeyPressed(KEY_DOWN) ||
        IsKeyPressed(KEY_W) ||
        IsKeyPressed(KEY_S))
    {
        menu->selectedOption = 1 - menu->selectedOption;
    }

    if (IsKeyPressed(KEY_ENTER))
    {
        return menu->selectedOption;
    }

    return -1;
}

void Menu_Draw(const Menu *menu)
{
    float scale = 320.0f / menu->title.width;

    DrawTextureEx(
        menu->title,
        (Vector2){
            (SCREEN_WIDTH - 320.0f) / 2.0f,
            35.0f
        },
        0.0f,
        scale,
        WHITE
    );

    const char *options[] = {
        "PLAY",
        "EXIT"
    };

    for (int i = 0; i < 2; i++)
    {
        Color color = WHITE;

        if (menu->selectedOption == i)
            color = YELLOW;

        int fontSize = 32;
        int textWidth = MeasureText(options[i], fontSize);

        DrawText(
            options[i],
            (SCREEN_WIDTH - textWidth) / 2,
            300 + i * 50,
            fontSize,
            color
        );
    }

    const char *hint = "UP / DOWN - SELECT   ENTER - CONFIRM";

    DrawText(
        hint,
        (SCREEN_WIDTH - MeasureText(hint, 14)) / 2,
        440,
        14,
        LIGHTGRAY
    );
}

void Menu_Destroy(Menu *menu)
{
    UnloadTexture(menu->title);
}