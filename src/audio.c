#include "audio.h"
#include "raylib.h"
#include <math.h>

static Music backgroundMusic;

static Sound shootSound;
static Sound enemyExplosion;
static Sound playerExplosion;

static Sound Audio_CreateShootSound(void)
{
    short samples[4410];

    for (int i = 0; i < 4410; i++)
    {
        float t = (float)i / 44100.0f;

        float envelope = 1.0f - t / 0.1f;

        float phase = 6.2831853f *
            (1200.0f * t - 4500.0f * t * t);

        samples[i] = (short)(
            sinf(phase) * envelope * 16000.0f
        );
    }

    Wave wave = {0};

    wave.frameCount = 4410;
    wave.sampleRate = 44100;
    wave.sampleSize = 16;
    wave.channels = 1;
    wave.data = samples;

    return LoadSoundFromWave(wave);
}

void Audio_Init(void)
{
    InitAudioDevice();

    backgroundMusic = LoadMusicStream(
        "assets/audio/background.mp3"
    );

    enemyExplosion = LoadSound(
        "assets/audio/snd_explosion1.wav"
    );

    playerExplosion = LoadSound(
        "assets/audio/snd_explosion2.wav"
    );

    shootSound = Audio_CreateShootSound();

    SetMusicVolume(backgroundMusic, 0.35f);

    SetSoundVolume(shootSound, 0.25f);
    SetSoundVolume(enemyExplosion, 0.55f);
    SetSoundVolume(playerExplosion, 0.75f);

    backgroundMusic.looping = true;

    PlayMusicStream(backgroundMusic);
}

void Audio_Update(void)
{
    UpdateMusicStream(backgroundMusic);
}

void Audio_PlayShoot(void)
{
    PlaySound(shootSound);
}

void Audio_PlayEnemyExplosion(void)
{
    PlaySound(enemyExplosion);
}

void Audio_PlayPlayerExplosion(void)
{
    PlaySound(playerExplosion);
}

void Audio_Destroy(void)
{
    StopMusicStream(backgroundMusic);

    UnloadMusicStream(backgroundMusic);

    UnloadSound(shootSound);
    UnloadSound(enemyExplosion);
    UnloadSound(playerExplosion);

    CloseAudioDevice();
}
