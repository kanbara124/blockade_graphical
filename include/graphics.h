#ifndef GRAPHICS_H
#define GRAPHICS_H

#include <SDL2/SDL.h>
#include "snake.h"

// 窗口常量
#define WINDOW_WIDTH (GRID_WIDTH * GRID_SIZE)
#define WINDOW_HEIGHT (GRID_HEIGHT * GRID_SIZE)

// 颜色定义
#define COLOR_BLACK 0, 0, 0, 255
#define COLOR_WHITE 255, 255, 255, 255
#define COLOR_GREEN 0, 255, 0, 255
#define COLOR_RED 255, 0, 0, 255
#define COLOR_BLUE 0, 0, 255, 255

// 函数声明
int init_graphics(SDL_Window** window, SDL_Renderer** renderer);
void draw_border(SDL_Renderer* renderer);
void draw_snake(SDL_Renderer* renderer, Snake* snake);
void draw_food(SDL_Renderer* renderer, Food* food);
void draw_obstacles(SDL_Renderer* renderer, GameState* game);
void draw_digit(SDL_Renderer* renderer, int digit, int x, int y, int size);
void draw_score(SDL_Renderer* renderer, int score);
void draw_high_score(SDL_Renderer* renderer, int high_score);
void update_graphics(SDL_Renderer* renderer, GameState* game, int high_score);
void cleanup_graphics(SDL_Window* window, SDL_Renderer* renderer);
void toggle_fullscreen(SDL_Window* window);

#endif