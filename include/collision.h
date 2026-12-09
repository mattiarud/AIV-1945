#ifndef COLLISION_H
#define COLLISION_H

#include "player.h"
#include "enemy.h"
#include "bullet.h"
#include "explosion.h"

void Collision_Update(
    Player *player,
    EnemyPool *enemies,
    BulletPool *playerBullets,
    BulletPool *enemyBullets,
    ExplosionPool *explosions
);

#endif
