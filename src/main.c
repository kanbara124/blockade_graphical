#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>
#include <windows.h>
#include "snake.h"

// 清屏函数
void clear_screen() {
    system("cls");
}

// 绘制游戏界面
void draw_game(GameState* game) {
    clear_screen();
    
    // 绘制顶部边界
    for (int i = 0; i < GRID_WIDTH + 2; i++) {
        printf("#");
    }
    printf("\n");
    
    // 绘制游戏区域
    for (int y = 0; y < GRID_HEIGHT; y++) {
        printf("#");
        for (int x = 0; x < GRID_WIDTH; x++) {
            // 绘制蛇头
            if (x == game->snake.x && y == game->snake.y) {
                printf("O");
            }
            // 绘制蛇身
            else {
                int is_body = 0;
                for (int i = 0; i < game->snake.length; i++) {
                    if (x == game->snake.body_x[i] && y == game->snake.body_y[i]) {
                        printf("*");
                        is_body = 1;
                        break;
                    }
                }
                // 绘制食物
                if (!is_body) {
                    if (x == game->food.x && y == game->food.y) {
                        printf("F");
                    } else {
                        printf(" ");
                    }
                }
            }
        }
        printf("#\n");
    }
    
    // 绘制底部边界
    for (int i = 0; i < GRID_WIDTH + 2; i++) {
        printf("#");
    }
    printf("\n");
    
    // 显示分数
    printf("Score: %d\n", game->score);
    if (game->game_over) {
        printf("Game Over! Press any key to exit.\n");
    }
}

// 处理输入
void handle_input(GameState* game) {
    if (_kbhit()) {
        char key = _getch();
        switch (key) {
            case 'w':
            case 'W':
                if (game->snake.direction != DOWN) {
                    game->snake.direction = UP;
                }
                break;
            case 's':
            case 'S':
                if (game->snake.direction != UP) {
                    game->snake.direction = DOWN;
                }
                break;
            case 'a':
            case 'A':
                if (game->snake.direction != RIGHT) {
                    game->snake.direction = LEFT;
                }
                break;
            case 'd':
            case 'D':
                if (game->snake.direction != LEFT) {
                    game->snake.direction = RIGHT;
                }
                break;
        }
    }
}

int main() {
    srand((unsigned)time(NULL));
    GameState game = {0};
    init_game(&game, MEDIUM);

    while (!game.game_over) {
        draw_game(&game);
        handle_input(&game);
        update_game(&game);
        Sleep(200); // 控制游戏速度
    }
    
    draw_game(&game);
    _getch();
    
    // 释放内存
    free(game.snake.body_x);
    free(game.snake.body_y);
    
    return 0;
}