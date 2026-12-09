#define CLOVE_SUITE_NAME PlayerSuite

#include "clove-unit.h"
#include "player.h"
#include "config.h"

static Player CreateTestPlayer(void)
{
    Player player = {0};

    player.energy = PLAYER_MAX_ENERGY;
    player.lives = PLAYER_START_LIVES;
    player.width = PLAYER_WIDTH;
    player.height = PLAYER_HEIGHT;

    return player;
}

CLOVE_TEST(TakeDamage)
{
    Player player = CreateTestPlayer();

    Player_TakeDamage(&player, 20);

    CLOVE_INT_EQ(80, player.energy);
    CLOVE_INT_EQ(3, player.lives);
}

CLOVE_TEST(LoseLife)
{
    Player player = CreateTestPlayer();

    Player_TakeDamage(&player, PLAYER_MAX_ENERGY);

    CLOVE_INT_EQ(2, player.lives);
    CLOVE_INT_EQ(PLAYER_MAX_ENERGY, player.energy);
    CLOVE_FLOAT_EQ(PLAYER_RESPAWN_TIME, player.respawnTimer);
}

CLOVE_TEST(ControlDisabledDuringRespawn)
{
    Player player = CreateTestPlayer();

    Player_TakeDamage(&player, PLAYER_MAX_ENERGY);

    CLOVE_IS_FALSE(Player_CanControl(&player));
}

CLOVE_TEST(InvulnerabilityDuringRespawn)
{
    Player player = CreateTestPlayer();

    Player_TakeDamage(&player, PLAYER_MAX_ENERGY);
    Player_TakeDamage(&player, 20);

    CLOVE_INT_EQ(PLAYER_MAX_ENERGY, player.energy);
    CLOVE_INT_EQ(2, player.lives);
}

CLOVE_TEST(GameOver)
{
    Player player = CreateTestPlayer();

    player.lives = 1;

    Player_TakeDamage(&player, PLAYER_MAX_ENERGY);

    CLOVE_INT_EQ(0, player.lives);
    CLOVE_INT_EQ(0, player.energy);
    CLOVE_IS_TRUE(Player_IsGameOver(&player));
    CLOVE_IS_FALSE(Player_CanControl(&player));
}