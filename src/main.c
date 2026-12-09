#include "raylib.h"
#include "config.h"
#include "player.h"
#include "bullet.h"
#include "enemy.h"
#include "collision.h"
#include "explosion.h"
#include "level.h"
#include "ui.h"
#include "audio.h"
#include "menu.h"
#include "perk.h"

static void RunGame(void)
{
    Level level;
    Level_Init(&level);

    UI ui;
    UI_Init(&ui);

    Player player;
    Player_Init(&player);

    BulletPool bulletPool;
    BulletPool_Init(&bulletPool);

    BulletPool enemyBulletPool;
    BulletPool_InitEnemy(&enemyBulletPool);

    EnemyPool enemyPool;
    EnemyPool_Init(&enemyPool);

    ExplosionPool explosionPool;
    ExplosionPool_Init(&explosionPool);

    PerkPool perkPool;
    PerkPool_Init(&perkPool);

    GameState state = GAME_STATE_PLAYING;

    while (!WindowShouldClose())
    {
        float deltaTime = GetFrameTime();

        Audio_Update();

        ExplosionPool_Update(
            &explosionPool,
            deltaTime
        );

        if (state == GAME_STATE_PLAYING)
        {
            Level_Update(&level, deltaTime);
            Player_Update(&player, deltaTime);

            BulletPool_Update(&bulletPool, deltaTime);

            BulletPool_Update(
                &enemyBulletPool,
                deltaTime
            );

            EnemyPool_Update(
                &enemyPool,
                &enemyBulletPool,
                deltaTime
            );

            if (Player_CanControl(&player) &&
                IsKeyDown(KEY_SPACE))
            {
                Vector2 bulletPosition = {
                    player.position.x + player.width / 2.0f
                        - bulletPool.texture.width / 2.0f,

                    player.position.y
                        - bulletPool.texture.height
                };

                if (BulletPool_Spawn(
                    &bulletPool,
                    bulletPosition
                ))
                {
                    Audio_PlayShoot();
                }
            }

            Collision_Update(
                &player,
                &enemyPool,
                &bulletPool,
                &enemyBulletPool,
                &explosionPool
            );

            PerkPool_Update(
                &perkPool,
                &player,
                deltaTime
            );

            if (Player_IsGameOver(&player))
            {
                state = GAME_STATE_GAME_OVER;
            }
        }
        else if (state == GAME_STATE_GAME_OVER)
        {
            if (IsKeyPressed(KEY_ENTER))
            {
                break;
            }
        }

        // Rendering
        BeginDrawing();

        ClearBackground(DARKBLUE);

        Level_Draw(&level);

        EnemyPool_Draw(&enemyPool);

        BulletPool_Draw(&bulletPool);
        BulletPool_Draw(&enemyBulletPool);

        PerkPool_Draw(&perkPool);

        Player_Draw(&player);

        ExplosionPool_Draw(&explosionPool);

        UI_Draw(&ui, &player);

        if (state == GAME_STATE_GAME_OVER)
        {
            DrawRectangle(
                0, 0,
                SCREEN_WIDTH, PLAY_AREA_HEIGHT,
                Fade(BLACK, 0.65f)
            );

            const char *message = "GAME OVER";

            DrawText(
                message,
                (SCREEN_WIDTH - MeasureText(message, 40)) / 2,
                130,
                40,
                RED
            );

            const char *score =
                TextFormat("FINAL SCORE: %i", player.score);

            DrawText(
                score,
                (SCREEN_WIDTH - MeasureText(score, 24)) / 2,
                200,
                24,
                WHITE
            );

            const char *hint = "PRESS ENTER FOR MENU";

            DrawText(
                hint,
                (SCREEN_WIDTH - MeasureText(hint, 18)) / 2,
                270,
                18,
                YELLOW
            );
        }

        EndDrawing();
    }

    // Cleanup
    PerkPool_Destroy(&perkPool);

    ExplosionPool_Destroy(&explosionPool);

    EnemyPool_Destroy(&enemyPool);

    BulletPool_Destroy(&enemyBulletPool);
    BulletPool_Destroy(&bulletPool);

    Player_Destroy(&player);

    UI_Destroy(&ui);
    Level_Destroy(&level);
}

int main(void)
{
    InitWindow(
        SCREEN_WIDTH,
        SCREEN_HEIGHT,
        "AIV 1945"
    );

    SetTargetFPS(TARGET_FPS);

    // Window icon
    Image icon = LoadImage("assets/ui/life.png");

    SetWindowIcon(icon);
    UnloadImage(icon);

    Audio_Init();

    Menu menu;
    Menu_Init(&menu);

    GameState state = GAME_STATE_MENU;

    bool running = true;
    bool waitForEnterRelease = false;

    while (running && !WindowShouldClose())
    {
        Audio_Update();

        if (state == GAME_STATE_MENU)
        {
            int option = -1;

            if (waitForEnterRelease)
            {
                if (IsKeyUp(KEY_ENTER))
                {
                    waitForEnterRelease = false;
                }
            }
            else
            {
                option = Menu_Update(&menu);
            }

            if (option == 0)
            {
                state = GAME_STATE_PLAYING;
                continue;
            }

            if (option == 1)
            {
                running = false;
                break;
            }

            BeginDrawing();

            ClearBackground((Color){15, 25, 40, 255});

            Menu_Draw(&menu);

            EndDrawing();
        }
        else if (state == GAME_STATE_PLAYING)
        {
            RunGame();

            menu.selectedOption = 0;
            state = GAME_STATE_MENU;

            waitForEnterRelease = true;
        }
    }

    Menu_Destroy(&menu);

    Audio_Destroy();

    CloseWindow();

    return 0;
}