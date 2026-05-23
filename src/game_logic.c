#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "snake.h"

#ifdef USE_SDL_LOG
#include <SDL2/SDL.h>
#endif

// 最高分文件路径
#define HIGH_SCORE_FILE "high_score.txt"

// 初始化蛇
void init_snake(Snake* snake) {
    // 初始位置在屏幕中央
    snake->x = GRID_WIDTH / 2;
    snake->y = GRID_HEIGHT / 2;
    snake->direction = RIGHT;
    snake->length = 3;
    
    // 释放旧的蛇身数组（指针必须是有效的或 NULL）
    if (snake->body_x != NULL) {
        free(snake->body_x);
        snake->body_x = NULL;
    }
    if (snake->body_y != NULL) {
        free(snake->body_y);
        snake->body_y = NULL;
    }
    
    // 分配蛇身数组
    snake->body_x = (int*)malloc(snake->length * sizeof(int));
    snake->body_y = (int*)malloc(snake->length * sizeof(int));
    if (snake->body_x == NULL || snake->body_y == NULL) {
        fprintf(stderr, "蛇身内存分配失败\n");
        exit(1);
    }

    // 初始化蛇身位置
    for (int i = 0; i < snake->length; i++) {
        snake->body_x[i] = snake->x - i;
        snake->body_y[i] = snake->y;
    }
}

// 移动蛇
void move_snake(Snake* snake) {
    // 保存蛇头的旧位置
    int old_x = snake->x;
    int old_y = snake->y;
    
    // 根据方向移动蛇头
    switch (snake->direction) {
        case UP:
            snake->y--;
            break;
        case DOWN:
            snake->y++;
            break;
        case LEFT:
            snake->x--;
            break;
        case RIGHT:
            snake->x++;
            break;
    }
    
    // 更新蛇身
    for (int i = snake->length - 1; i > 0; i--) {
        snake->body_x[i] = snake->body_x[i - 1];
        snake->body_y[i] = snake->body_y[i - 1];
    }
    
    // 蛇头的旧位置成为新的蛇身
    snake->body_x[0] = old_x;
    snake->body_y[0] = old_y;
}

// 检查位置是否与障碍物冲突
static int is_position_obstructed(int x, int y, GameState* game) {
    for (int i = 0; i < game->obstacle_count; i++) {
        if (game->obstacles[i].x == x && game->obstacles[i].y == y) {
            return 1;
        }
    }
    return 0;
}

// 检查位置是否与蛇冲突
static int is_position_on_snake(int x, int y, Snake* snake) {
    if (snake->x == x && snake->y == y) {
        return 1;
    }
    for (int i = 0; i < snake->length; i++) {
        if (snake->body_x[i] == x && snake->body_y[i] == y) {
            return 1;
        }
    }
    return 0;
}

// 检查位置是否在蛇前进方向上2格内
static int is_position_in_snake_path(int x, int y, Snake* snake) {
    int head_x = snake->x;
    int head_y = snake->y;
    
    switch (snake->direction) {
        case UP:
            if (x == head_x && (y == head_y - 1 || y == head_y - 2)) {
                return 1;
            }
            break;
        case DOWN:
            if (x == head_x && (y == head_y + 1 || y == head_y + 2)) {
                return 1;
            }
            break;
        case LEFT:
            if (y == head_y && (x == head_x - 1 || x == head_x - 2)) {
                return 1;
            }
            break;
        case RIGHT:
            if (y == head_y && (x == head_x + 1 || x == head_x + 2)) {
                return 1;
            }
            break;
    }
    return 0;
}

// 检测碰撞
int check_collision(Snake* snake, GameState* game) {
    // 检测边界碰撞
    if (snake->x < 0 || snake->x >= GRID_WIDTH || snake->y < 0 || snake->y >= GRID_HEIGHT) {
        return 1;
    }
    
    // 检测自身碰撞
    for (int i = 1; i < snake->length; i++) {
        if (snake->x == snake->body_x[i] && snake->y == snake->body_y[i]) {
            return 1;
        }
    }
    
    // 检测障碍物碰撞
    if (is_position_obstructed(snake->x, snake->y, game)) {
        return 1;
    }
    
    return 0;
}

// 生成食物
void generate_food(Food* food, Snake* snake, GameState* game) {
    // 先用随机试探（快速路径）
    for (int attempt = 0; attempt < 100; attempt++) {
        food->x = rand() % GRID_WIDTH;
        food->y = rand() % GRID_HEIGHT;
        if (!is_position_on_snake(food->x, food->y, snake)
            && !is_position_obstructed(food->x, food->y, game)) {
            return;
        }
    }

    // 随机试探多次失败说明剩余空格很少，全盘扫描
    for (int y = 0; y < GRID_HEIGHT; y++) {
        for (int x = 0; x < GRID_WIDTH; x++) {
            if (!is_position_on_snake(x, y, snake)
                && !is_position_obstructed(x, y, game)) {
                food->x = x;
                food->y = y;
                return;
            }
        }
    }

    // 棋盘已满（通关），放到不可达位置
    food->x = -1;
    food->y = -1;
}

// 添加障碍
void add_obstacle(GameState* game) {
    if (game->obstacle_count >= MAX_OBSTACLES) {
        return;
    }

    int x = 0, y = 0;
    int found = 0;

    for (int attempt = 0; attempt < 200; attempt++) {
        x = rand() % GRID_WIDTH;
        y = rand() % GRID_HEIGHT;

        if (is_position_on_snake(x, y, &game->snake)) continue;
        if (is_position_in_snake_path(x, y, &game->snake)) continue;
        if (game->food.x == x && game->food.y == y) continue;
        if (is_position_obstructed(x, y, game)) continue;

        found = 1;
        break;
    }

    if (!found) {
        // 找不到合法位置，跳过这次添加，避免死循环
        return;
    }

    game->obstacles[game->obstacle_count].x = x;
    game->obstacles[game->obstacle_count].y = y;
    game->obstacle_count++;
#ifdef USE_SDL_LOG
    SDL_Log("添加障碍，当前障碍数: %d", game->obstacle_count);
#endif
}

// 初始化游戏
// 注意：调用者必须先把 GameState 零初始化（GameState g = {0};），
// 否则 init_snake 内部 free 旧蛇身时会读到野指针。
void init_game(GameState* game, Difficulty difficulty) {
    // 初始化分数
    game->score = 0;
    game->game_over = 0;
    game->paused = 0;
    game->difficulty = difficulty;

    // 初始化障碍
    game->obstacle_count = 0;
    game->last_obstacle_score = 0;

    // 根据难度级别设置速度
    switch (difficulty) {
        case EASY:
            game->speed = 300;  // 300ms per frame
            break;
        case MEDIUM:
            game->speed = 200;  // 200ms per frame
            break;
        case HARD:
            game->speed = 100;  // 100ms per frame
            break;
    }
    
    // 初始化蛇
    init_snake(&game->snake);
    
    // 生成食物
    generate_food(&game->food, &game->snake, game);
}

// 读取最高分
int read_high_score() {
    FILE* file = fopen(HIGH_SCORE_FILE, "r");
    int high_score = 0;
    
    if (file != NULL) {
        if (fscanf(file, "%d", &high_score) != 1) {
            high_score = 0;
        }
        fclose(file);
    }
    
    return high_score;
}

// 保存最高分
void save_high_score(int score) {
    int current_high = read_high_score();
    
    if (score > current_high) {
        FILE* file = fopen(HIGH_SCORE_FILE, "w");
        if (file != NULL) {
            fprintf(file, "%d", score);
            fclose(file);
        }
    }
}

// 更新游戏
void update_game(GameState* game) {
    // 移动蛇
    move_snake(&game->snake);
    
    // 检测碰撞
    if (check_collision(&game->snake, game)) {
        game->game_over = 1;
        save_high_score(game->score);
        return;
    }
    
    // 检测是否吃到食物
    if (game->snake.x == game->food.x && game->snake.y == game->food.y) {
        int old_score = game->score;
        game->score += 10;
#ifdef USE_SDL_LOG
        SDL_Log("分数变化: %d -> %d", old_score, game->score);
#endif
        
        // 增加蛇的长度
        game->snake.length++;
        int* new_body_x = (int*)realloc(game->snake.body_x, game->snake.length * sizeof(int));
        int* new_body_y = (int*)realloc(game->snake.body_y, game->snake.length * sizeof(int));
        if (new_body_x == NULL || new_body_y == NULL) {
            fprintf(stderr, "蛇身扩容失败\n");
            free(new_body_x);
            free(new_body_y);
            exit(1);
        }
        game->snake.body_x = new_body_x;
        game->snake.body_y = new_body_y;

        if (game->snake.length > 1) {
            game->snake.body_x[game->snake.length - 1] = game->snake.body_x[game->snake.length - 2];
            game->snake.body_y[game->snake.length - 1] = game->snake.body_y[game->snake.length - 2];
        }
        
        // 生成新的食物
        generate_food(&game->food, &game->snake, game);
        
        // 检查是否需要添加障碍
        if (game->score > 80) {
            int target_score = 80 + ((game->score - 80) / 30) * 30;
            if (target_score > game->last_obstacle_score) {
                add_obstacle(game);
                game->last_obstacle_score = target_score;
            }
        }
    }
}
