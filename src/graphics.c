#include <SDL2/SDL.h>
#include <stdio.h>
#include <string.h>
#include "snake.h"
#include "graphics.h"

// 初始化图形界面
int init_graphics(SDL_Window** window, SDL_Renderer** renderer) {
    // 初始化SDL
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("SDL初始化失败: %s\n", SDL_GetError());
        return 0;
    }
    
    // 创建窗口，添加SDL_WINDOW_RESIZABLE标志，允许窗口大小调整
    *window = SDL_CreateWindow(
        "贪吃蛇",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE
    );
    
    if (*window == NULL) {
        printf("窗口创建失败: %s\n", SDL_GetError());
        SDL_Quit();
        return 0;
    }
    
    // 创建渲染器
    *renderer = SDL_CreateRenderer(*window, -1, SDL_RENDERER_ACCELERATED);
    
    if (*renderer == NULL) {
        printf("渲染器创建失败: %s\n", SDL_GetError());
        SDL_DestroyWindow(*window);
        SDL_Quit();
        return 0;
    }
    
    return 1;
}

// 切换全屏模式
void toggle_fullscreen(SDL_Window* window) {
    Uint32 flags = SDL_GetWindowFlags(window);
    if (flags & SDL_WINDOW_FULLSCREEN) {
        // 退出全屏模式
        SDL_SetWindowFullscreen(window, 0);
    } else {
        // 进入全屏模式
        SDL_SetWindowFullscreen(window, SDL_WINDOW_FULLSCREEN_DESKTOP);
    }
}

// 绘制地图边界
void draw_border(SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    
    // 上边界
    SDL_Rect top_border = {0, 0, WINDOW_WIDTH, 4};
    SDL_RenderFillRect(renderer, &top_border);
    
    // 下边界
    SDL_Rect bottom_border = {0, WINDOW_HEIGHT - 4, WINDOW_WIDTH, 4};
    SDL_RenderFillRect(renderer, &bottom_border);
    
    // 左边界
    SDL_Rect left_border = {0, 0, 4, WINDOW_HEIGHT};
    SDL_RenderFillRect(renderer, &left_border);
    
    // 右边界
    SDL_Rect right_border = {WINDOW_WIDTH - 4, 0, 4, WINDOW_HEIGHT};
    SDL_RenderFillRect(renderer, &right_border);
}

// 绘制蛇
void draw_snake(SDL_Renderer* renderer, Snake* snake) {
    // 设置蛇头颜色
    SDL_SetRenderDrawColor(renderer, COLOR_GREEN);
    
    // 绘制蛇头
    SDL_Rect head_rect = {
        snake->x * GRID_SIZE,
        snake->y * GRID_SIZE,
        GRID_SIZE,
        GRID_SIZE
    };
    SDL_RenderFillRect(renderer, &head_rect);
    
    // 设置蛇身颜色
    SDL_SetRenderDrawColor(renderer, 0, 200, 0, 255);
    
    // 绘制蛇身
    for (int i = 0; i < snake->length; i++) {
        SDL_Rect body_rect = {
            snake->body_x[i] * GRID_SIZE,
            snake->body_y[i] * GRID_SIZE,
            GRID_SIZE,
            GRID_SIZE
        };
        SDL_RenderFillRect(renderer, &body_rect);
    }
}

// 绘制食物
void draw_food(SDL_Renderer* renderer, Food* food) {
    // 设置食物颜色为红色
    SDL_SetRenderDrawColor(renderer, COLOR_RED);
    
    // 绘制食物
    SDL_Rect food_rect = {
        food->x * GRID_SIZE,
        food->y * GRID_SIZE,
        GRID_SIZE,
        GRID_SIZE
    };
    SDL_RenderFillRect(renderer, &food_rect);
}

// 绘制障碍
void draw_obstacles(SDL_Renderer* renderer, GameState* game) {
    for (int i = 0; i < game->obstacle_count; i++) {
        SDL_Rect obstacle_rect = {
            game->obstacles[i].x * GRID_SIZE,
            game->obstacles[i].y * GRID_SIZE,
            GRID_SIZE,
            GRID_SIZE
        };

        // 灰色填充
        SDL_SetRenderDrawColor(renderer, 128, 128, 128, 255);
        SDL_RenderFillRect(renderer, &obstacle_rect);

        // 深色边框
        SDL_SetRenderDrawColor(renderer, 80, 80, 80, 255);
        SDL_RenderDrawRect(renderer, &obstacle_rect);
    }
}

// 数字的像素矩阵定义（5x7）
const int digits[10][7][5] = {
    // 0
    {
        {1,1,1,1,1},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,1,1,1,1}
    },
    // 1
    {
        {0,0,1,0,0},
        {0,1,1,0,0},
        {0,0,1,0,0},
        {0,0,1,0,0},
        {0,0,1,0,0},
        {0,0,1,0,0},
        {1,1,1,1,1}
    },
    // 2
    {
        {1,1,1,1,1},
        {0,0,0,0,1},
        {0,0,0,0,1},
        {1,1,1,1,1},
        {1,0,0,0,0},
        {1,0,0,0,0},
        {1,1,1,1,1}
    },
    // 3
    {
        {1,1,1,1,1},
        {0,0,0,0,1},
        {0,0,0,0,1},
        {1,1,1,1,1},
        {0,0,0,0,1},
        {0,0,0,0,1},
        {1,1,1,1,1}
    },
    // 4
    {
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,1,1,1,1},
        {0,0,0,0,1},
        {0,0,0,0,1},
        {0,0,0,0,1}
    },
    // 5
    {
        {1,1,1,1,1},
        {1,0,0,0,0},
        {1,0,0,0,0},
        {1,1,1,1,1},
        {0,0,0,0,1},
        {0,0,0,0,1},
        {1,1,1,1,1}
    },
    // 6
    {
        {1,1,1,1,1},
        {1,0,0,0,0},
        {1,0,0,0,0},
        {1,1,1,1,1},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,1,1,1,1}
    },
    // 7
    {
        {1,1,1,1,1},
        {0,0,0,0,1},
        {0,0,0,0,1},
        {0,0,0,0,1},
        {0,0,0,0,1},
        {0,0,0,0,1},
        {0,0,0,0,1}
    },
    // 8
    {
        {1,1,1,1,1},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,1,1,1,1},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,1,1,1,1}
    },
    // 9
    {
        {1,1,1,1,1},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,1,1,1,1},
        {0,0,0,0,1},
        {0,0,0,0,1},
        {1,1,1,1,1}
    }
};

// 绘制单个数字
void draw_digit(SDL_Renderer* renderer, int digit, int x, int y, int size) {
    if (digit < 0 || digit > 9) return;
    
    for (int row = 0; row < 7; row++) {
        for (int col = 0; col < 5; col++) {
            if (digits[digit][row][col]) {
                SDL_Rect pixel = {
                    x + col * size,
                    y + row * size,
                    size,
                    size
                };
                SDL_RenderFillRect(renderer, &pixel);
            }
        }
    }
}

// 绘制得分
void draw_score(SDL_Renderer* renderer, int score) {
    // 绘制文字背景（右上角）
    SDL_Rect score_rect = {
        WINDOW_WIDTH - 100,
        10,
        90,
        40
    };
    SDL_SetRenderDrawColor(renderer, 50, 50, 50, 255);
    SDL_RenderFillRect(renderer, &score_rect);
    
    // 绘制分数边框
    SDL_SetRenderDrawColor(renderer, 100, 100, 100, 255);
    SDL_RenderDrawRect(renderer, &score_rect);
    
    // 绘制分数数字（使用像素矩阵绘制）
    SDL_SetRenderDrawColor(renderer, COLOR_WHITE);
    char score_text[20];
    snprintf(score_text, sizeof(score_text), "%d", score);
    int len = strlen(score_text);
    int x = WINDOW_WIDTH - 50 - (len - 1) * (5 * 4 + 5);
    int y = 15;
    int digit_size = 4;
    
    for (int i = 0; score_text[i] != '\0'; i++) {
        int digit = score_text[i] - '0';
        draw_digit(renderer, digit, x + i * (5 * digit_size + 5), y, digit_size);
    }
}

// 绘制最高分
void draw_high_score(SDL_Renderer* renderer, int high_score) {
    // 绘制文字背景（左上角）
    SDL_Rect high_score_rect = {
        10,
        10,
        90,
        40
    };
    SDL_SetRenderDrawColor(renderer, 50, 50, 255, 255);
    SDL_RenderFillRect(renderer, &high_score_rect);
    
    // 绘制最高分边框
    SDL_SetRenderDrawColor(renderer, 100, 100, 255, 255);
    SDL_RenderDrawRect(renderer, &high_score_rect);
    
    // 绘制最高分数字（使用像素矩阵绘制）
    SDL_SetRenderDrawColor(renderer, COLOR_WHITE);
    char high_score_text[20];
    snprintf(high_score_text, sizeof(high_score_text), "%d", high_score);
    int len = strlen(high_score_text);
    int x = 80 - (len - 1) * (5 * 4 + 5);
    int y = 15;
    int digit_size = 4;
    
    for (int i = 0; high_score_text[i] != '\0'; i++) {
        int digit = high_score_text[i] - '0';
        draw_digit(renderer, digit, x + i * (5 * digit_size + 5), y, digit_size);
    }
}

// 更新图形界面
void update_graphics(SDL_Renderer* renderer, GameState* game, int high_score) {
    // 清空屏幕
    SDL_SetRenderDrawColor(renderer, COLOR_BLACK);
    SDL_RenderClear(renderer);
    
    // 绘制障碍（先画，在最下面）
    draw_obstacles(renderer, game);
    
    // 绘制蛇
    draw_snake(renderer, &game->snake);
    
    // 绘制食物
    draw_food(renderer, &game->food);
    
    // 绘制得分
    draw_score(renderer, game->score);
    
    // 绘制最高分
    draw_high_score(renderer, high_score);
    
    // 绘制边界
    draw_border(renderer);
    
    // 渲染到屏幕
    SDL_RenderPresent(renderer);
}

// 清理图形界面
void cleanup_graphics(SDL_Window* window, SDL_Renderer* renderer) {
    // 清理SDL资源
    if (renderer != NULL) {
        SDL_DestroyRenderer(renderer);
    }
    if (window != NULL) {
        SDL_DestroyWindow(window);
    }
    SDL_Quit();
}