#ifndef AUDIO_H
#define AUDIO_H

#include <SDL2/SDL_mixer.h>

typedef struct {
    Mix_Music* background_music;
    Mix_Chunk* eat_sound;
    Mix_Chunk* gameover_sound;
    Mix_Chunk* move_sound;
    int music_enabled;
    int sound_enabled;
    int music_volume;
    int sound_volume;
} AudioState;

int init_audio(AudioState* audio);
void cleanup_audio(AudioState* audio);

void play_background_music(AudioState* audio);
void stop_background_music(AudioState* audio);
void pause_background_music(AudioState* audio);
void resume_background_music(AudioState* audio);

void play_eat_sound(AudioState* audio);
void play_gameover_sound(AudioState* audio);
void play_move_sound(AudioState* audio);

void toggle_music(AudioState* audio);
void toggle_sound(AudioState* audio);
void set_music_volume(AudioState* audio, int volume);
void set_sound_volume(AudioState* audio, int volume);

#endif
