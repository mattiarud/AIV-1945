#include "ui.h"
#include "config.h"

void UI_Init(UI *ui)
{
    ui->lifeIcon = LoadTexture("assets/ui/life.png");
}

void UI_Draw(const UI *ui, const Player *player)
{
    int y = PLAY_AREA_HEIGHT;

    // HUD background
    DrawRectangle(
        0, y,
        SCREEN_WIDTH, HUD_HEIGHT,
        DARKGRAY
    );

    DrawLine(
        0, y,
        SCREEN_WIDTH, y,
        LIGHTGRAY
    );

    // Lives
    DrawText("LIVES", 20, y + 8, 16, WHITE);

    for (int i = 0; i < player->lives; i++)
    {
        DrawTextureEx(
            ui->lifeIcon,
            (Vector2){
                20.0f + i * 28.0f,
                y + 30.0f
            },
            0.0f,
            0.75f,
            WHITE
        );
    }

    // Energy
    DrawText("ENERGY", 180, y + 8, 16, WHITE);

    int barWidth = 240;

    float energyRatio =
        (float)player->energy / PLAYER_MAX_ENERGY;

    Color energyColor = GREEN;

    if (energyRatio <= 0.2f)
        energyColor = RED;
    else if (energyRatio <= 0.5f)
        energyColor = ORANGE;

    DrawRectangle(
        180, y + 34,
        barWidth, 22,
        BLACK
    );

    DrawRectangle(
        183, y + 37,
        (int)((barWidth - 6) * energyRatio),
        16,
        energyColor
    );

    DrawRectangleLines(
        180, y + 34,
        barWidth, 22,
        WHITE
    );

    // Score
    DrawText("SCORE", 470, y + 8, 16, WHITE);

    DrawText(
        TextFormat("%06i", player->score),
        470, y + 32,
        26, WHITE
    );
}

void UI_Destroy(UI *ui)
{
    UnloadTexture(ui->lifeIcon);
}