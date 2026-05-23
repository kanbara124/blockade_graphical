#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "snake.h"
#include "graphics.h"
#include "audio.h"

typedef enum {
    GAME_STATE_PLAYING,
    GAME_STATE_GAME_OVER
} GameStateType;

void draw_game_over_screen(SDL_Renderer* renderer, GameState* game) {
    SDL_SetRenderDrawColor(renderer, COLOR_BLACK);
    SDL_RenderClear(renderer);

    SDL_Rect score_rect = {
        WINDOW_WIDTH / 2 - 60,
        WINDOW_HEIGHT / 2 - 20,
        120,
        40
    };

    SDL_SetRenderDrawColor(renderer, COLOR_WHITE);
    SDL_RenderDrawRect(renderer, &score_rect);

    char score_text[20];
    snprintf(score_text, sizeof(score_text), "%d", game->score);
    int len = strlen(score_text);
    int x = WINDOW_WIDTH / 2 + 20 - (len - 1) * (5 * 4 + 5);
    int y = WINDOW_HEIGHT / 2 - 5;
    int digit_size = 4;
    
    for (int i = 0; score_text[i] != '\0'; i++) {
        int digit = score_text[i] - '0';
        draw_digit(renderer, digit, x + i * (5 * digit_size + 5), y, digit_size);
    }
    
    SDL_RenderPresent(renderer);
}

int main(int argc, char *argv[]) {
    srand((unsigned)time(NULL));

    GameState game = {0};
    init_game(&game, MEDIUM);

    int high_score = read_high_score();

    SDL_Window* window = NULL;
    SDL_Renderer* renderer = NULL;

    if (!init_graphics(&window, &renderer)) {
        return 1;
    }

    AudioState audio;
    if (!init_audio(&audio)) {
        printf("警告: 音频初始化失败，游戏将在静音模式下运行\n");
    }

    play_background_music(&audio);

    int quit = 0;
    SDL_Event event;
    Uint32 last_time = SDL_GetTicks();
    GameStateType game_state = GAME_STATE_PLAYING;
    int restart_requested = 0;
    int last_score = 0;
    int gameover_sound_played = 0;
    int pending_direction = game.snake.direction;  // 缓冲方向输入，避免一帧内 180° 反向

    SDL_Log("游戏开始");
    
    while (!quit) {
        // 统一处理所有事件
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                quit = 1;
            } else if (event.type == SDL_KEYDOWN) {
                SDL_Log("按键: sym=%d, state=%d", event.key.keysym.sym, game_state);
                
                // 游戏结束时，任意键都可以重新游戏（除了ESC）
                if (game_state == GAME_STATE_GAME_OVER) {
                    if (event.key.keysym.sym == SDLK_ESCAPE) {
                        quit = 1;
                    } else {
                        SDL_Log("按任意键重新游戏");
                        restart_requested = 1;
                    }
                    continue;
                }
                
                // 游戏进行中的按键处理
                // 方向键写入 pending_direction，在下一 tick 才生效，
                // 防止一帧内连按两次方向键直接 180° 撞自己。
                switch (event.key.keysym.sym) {
                    case SDLK_UP:
                        if (game.snake.direction != DOWN && !game.paused) pending_direction = UP;
                        break;
                    case SDLK_DOWN:
                        if (game.snake.direction != UP && !game.paused) pending_direction = DOWN;
                        break;
                    case SDLK_LEFT:
                        if (game.snake.direction != RIGHT && !game.paused) pending_direction = LEFT;
                        break;
                    case SDLK_RIGHT:
                        if (game.snake.direction != LEFT && !game.paused) pending_direction = RIGHT;
                        break;
                    case SDLK_SPACE:
                        game.paused = !game.paused;
                        break;
                    case SDLK_ESCAPE:
                        quit = 1;
                        break;
                    case SDLK_F11:
                        toggle_fullscreen(window);
                        break;
                    case SDLK_m:
                        toggle_music(&audio);
                        break;
                    case SDLK_n:
                        toggle_sound(&audio);
                        break;
                }
            }
        }
        
        if (game_state == GAME_STATE_PLAYING) {
            Uint32 current_time = SDL_GetTicks();
            
            // 更新游戏逻辑（保持原速度）
            if (current_time - last_time > game.speed && !game.paused) {
                if (game.score > last_score) {
                    play_eat_sound(&audio);
                    last_score = game.score;
                }
                // 在 tick 时才把 pending 方向落地，避免反向死亡
                game.snake.direction = pending_direction;
                update_game(&game);
                last_time = current_time;
            }

            // 每一帧都渲染画面（提升刷新率）
            if (game.paused) {
                SDL_SetRenderDrawColor(renderer, COLOR_BLACK);
                SDL_RenderClear(renderer);
                SDL_SetRenderDrawColor(renderer, COLOR_WHITE);
                SDL_Rect text_rect = {WINDOW_WIDTH/2-50, WINDOW_HEIGHT/2-15, 100, 30};
                SDL_RenderFillRect(renderer, &text_rect);
                draw_high_score(renderer, high_score);
                SDL_RenderPresent(renderer);
            } else {
                update_graphics(renderer, &game, high_score);
            }

            if (game.game_over) {
                SDL_Log("游戏结束");
                high_score = read_high_score();  // update_game 内部可能已写入新最高分
                game_state = GAME_STATE_GAME_OVER;
                gameover_sound_played = 0;
                SDL_RaiseWindow(window);
            }
        } else if (game_state == GAME_STATE_GAME_OVER) {
            draw_game_over_screen(renderer, &game);
            
            if (!gameover_sound_played) {
                stop_background_music(&audio);
                play_gameover_sound(&audio);
                gameover_sound_played = 1;
            }
            
            if (restart_requested) {
                SDL_Log("开始重新游戏");
                init_game(&game, MEDIUM);
                pending_direction = game.snake.direction;
                high_score = read_high_score();
                last_score = 0;
                game_state = GAME_STATE_PLAYING;
                restart_requested = 0;
                gameover_sound_played = 0;
                last_time = SDL_GetTicks();
                play_background_music(&audio);
                SDL_Log("重新游戏完成");
            }
            
            SDL_Delay(16);
        }
    }
    
    cleanup_audio(&audio);
    cleanup_graphics(window, renderer);
    if (game.snake.body_x != NULL) free(game.snake.body_x);
    if (game.snake.body_y != NULL) free(game.snake.body_y);
    
    return 0;
}
