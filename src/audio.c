#include "audio.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <SDL2/SDL.h>

#define AUDIO_RATE 44100
#define AUDIO_CHANNELS 2
#define AUDIO_BUFFER_SIZE 2048

#define MUSIC_FILE "assets/background.ogg"
#define EAT_SOUND_FILE "assets/eat.mp3"
#define GAMEOVER_SOUND_FILE "assets/gameover.mp3"
#define MOVE_SOUND_FILE "assets/move.mp3"

int init_audio(AudioState* audio) {
    audio->background_music = NULL;
    audio->eat_sound = NULL;
    audio->gameover_sound = NULL;
    audio->move_sound = NULL;
    audio->music_enabled = 1;
    audio->sound_enabled = 1;
    audio->music_volume = MIX_MAX_VOLUME / 2;
    audio->sound_volume = MIX_MAX_VOLUME / 2;
    
    SDL_Log("正在初始化 SDL_mixer...");
    
    int mix_flags = MIX_INIT_MP3 | MIX_INIT_OGG;
    int mix_init_result = Mix_Init(mix_flags);
    if ((mix_init_result & mix_flags) != mix_flags) {
        SDL_Log("警告: 部分音频解码器初始化失败 (请求: %d, 实际: %d)", mix_flags, mix_init_result);
        SDL_Log("Mix_Init 错误: %s", Mix_GetError());
    } else {
        SDL_Log("音频解码器初始化成功");
    }
    
    if (Mix_OpenAudio(AUDIO_RATE, MIX_DEFAULT_FORMAT, AUDIO_CHANNELS, AUDIO_BUFFER_SIZE) < 0) {
        SDL_Log("SDL_mixer初始化失败: %s", Mix_GetError());
        return 0;
    }
    
    SDL_Log("SDL_mixer 初始化成功");
    SDL_Log("正在加载音频文件...");
    
    audio->background_music = Mix_LoadMUS(MUSIC_FILE);
    if (audio->background_music == NULL) {
        const char* err = Mix_GetError();
        SDL_Log("警告: 无法加载背景音乐 '%s': %s", MUSIC_FILE, err);
        if (strstr(err, "memory") != NULL || strstr(err, "Out of") != NULL) {
            SDL_Log("提示: 请确认音频文件格式正确 (支持 MP3/OGG/WAV)，当前文件可能是 M4A/AAC 格式");
        }
    } else {
        SDL_Log("背景音乐加载成功: %s", MUSIC_FILE);
    }
    
    audio->eat_sound = Mix_LoadWAV(EAT_SOUND_FILE);
    if (audio->eat_sound == NULL) {
        SDL_Log("警告: 无法加载吃食物音效 '%s': %s", EAT_SOUND_FILE, Mix_GetError());
    } else {
        SDL_Log("吃食物音效加载成功");
    }
    
    audio->gameover_sound = Mix_LoadWAV(GAMEOVER_SOUND_FILE);
    if (audio->gameover_sound == NULL) {
        SDL_Log("警告: 无法加载游戏结束音效 '%s': %s", GAMEOVER_SOUND_FILE, Mix_GetError());
    } else {
        SDL_Log("游戏结束音效加载成功");
    }
    
    audio->move_sound = Mix_LoadWAV(MOVE_SOUND_FILE);
    if (audio->move_sound == NULL) {
        SDL_Log("警告: 无法加载移动音效 '%s': %s", MOVE_SOUND_FILE, Mix_GetError());
    }
    
    Mix_VolumeMusic(audio->music_volume);
    if (audio->eat_sound) Mix_VolumeChunk(audio->eat_sound, audio->sound_volume);
    if (audio->gameover_sound) Mix_VolumeChunk(audio->gameover_sound, audio->sound_volume);
    if (audio->move_sound) Mix_VolumeChunk(audio->move_sound, audio->sound_volume);
    
    SDL_Log("音频系统初始化完成");
    return 1;
}

void cleanup_audio(AudioState* audio) {
    if (audio->background_music) {
        Mix_FreeMusic(audio->background_music);
        audio->background_music = NULL;
    }
    if (audio->eat_sound) {
        Mix_FreeChunk(audio->eat_sound);
        audio->eat_sound = NULL;
    }
    if (audio->gameover_sound) {
        Mix_FreeChunk(audio->gameover_sound);
        audio->gameover_sound = NULL;
    }
    if (audio->move_sound) {
        Mix_FreeChunk(audio->move_sound);
        audio->move_sound = NULL;
    }
    Mix_CloseAudio();
    Mix_Quit();
}

void play_background_music(AudioState* audio) {
    if (audio->music_enabled && audio->background_music) {
        if (Mix_PlayingMusic() == 0) {
            int result = Mix_PlayMusic(audio->background_music, -1);
            if (result == -1) {
                SDL_Log("播放背景音乐失败: %s", Mix_GetError());
            } else {
                SDL_Log("开始播放背景音乐");
            }
        }
    } else if (!audio->background_music) {
        SDL_Log("背景音乐未加载");
    }
}

void stop_background_music(AudioState* audio) {
    Mix_HaltMusic();
}

void pause_background_music(AudioState* audio) {
    if (Mix_PlayingMusic()) {
        Mix_PauseMusic();
    }
}

void resume_background_music(AudioState* audio) {
    if (Mix_PausedMusic()) {
        Mix_ResumeMusic();
    }
}

void play_eat_sound(AudioState* audio) {
    if (audio->sound_enabled && audio->eat_sound) {
        Mix_PlayChannel(-1, audio->eat_sound, 0);
    }
}

void play_gameover_sound(AudioState* audio) {
    if (audio->sound_enabled && audio->gameover_sound) {
        Mix_PlayChannel(-1, audio->gameover_sound, 0);
    }
}

void play_move_sound(AudioState* audio) {
    if (audio->sound_enabled && audio->move_sound) {
        Mix_PlayChannel(-1, audio->move_sound, 0);
    }
}

void toggle_music(AudioState* audio) {
    audio->music_enabled = !audio->music_enabled;
    if (audio->music_enabled) {
        resume_background_music(audio);
        play_background_music(audio);
    } else {
        pause_background_music(audio);
    }
}

void toggle_sound(AudioState* audio) {
    audio->sound_enabled = !audio->sound_enabled;
}

void set_music_volume(AudioState* audio, int volume) {
    if (volume < 0) volume = 0;
    if (volume > MIX_MAX_VOLUME) volume = MIX_MAX_VOLUME;
    audio->music_volume = volume;
    Mix_VolumeMusic(volume);
}

void set_sound_volume(AudioState* audio, int volume) {
    if (volume < 0) volume = 0;
    if (volume > MIX_MAX_VOLUME) volume = MIX_MAX_VOLUME;
    audio->sound_volume = volume;
    if (audio->eat_sound) Mix_VolumeChunk(audio->eat_sound, volume);
    if (audio->gameover_sound) Mix_VolumeChunk(audio->gameover_sound, volume);
    if (audio->move_sound) Mix_VolumeChunk(audio->move_sound, volume);
}
