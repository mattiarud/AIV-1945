#ifndef AUDIO_H
#define AUDIO_H

void Audio_Init(void);
void Audio_Update(void);

void Audio_PlayShoot(void);
void Audio_PlayEnemyExplosion(void);
void Audio_PlayPlayerExplosion(void);

void Audio_Destroy(void);

#endif