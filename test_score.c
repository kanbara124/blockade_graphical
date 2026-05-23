#include <stdio.h>
#include <stdlib.h>
#include "snake.h"

int main() {
    GameState game = {0};
    init_game(&game, MEDIUM);
    
    printf("初始分数: %d\n", game.score);
    
    for (int i = 0; i < 15; i++) {
        game.score += 10;
        printf("第%d次加分后: %d\n", i+1, game.score);
    }
    
    if (game.snake.body_x != NULL) free(game.snake.body_x);
    if (game.snake.body_y != NULL) free(game.snake.body_y);
    
    return 0;
}
