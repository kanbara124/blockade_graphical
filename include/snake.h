#ifndef SNAKE_H
#define SNAKE_H

// 方向定义
#define UP 0
#define DOWN 1
#define LEFT 2
#define RIGHT 3

// 游戏常量
#define GRID_SIZE 40
#define GRID_WIDTH 25
#define GRID_HEIGHT 20

// 蛇的数据结构
typedef struct {
    int x;          // 蛇头x坐标
    int y;          // 蛇头y坐标
    int direction;  // 移动方向
    int length;     // 蛇的长度
    int* body_x;    // 蛇身x坐标数组
    int* body_y;    // 蛇身y坐标数组
} Snake;

// 食物的数据结构
typedef struct {
    int x;          // 食物x坐标
    int y;          // 食物y坐标
} Food;

// 障碍的数据结构
typedef struct {
    int x;          // 障碍x坐标
    int y;          // 障碍y坐标
} Obstacle;

#define MAX_OBSTACLES 100

// 难度级别定义
typedef enum {
    EASY,       // 简单
    MEDIUM,     // 中等
    HARD        // 困难
} Difficulty;

// 游戏状态的数据结构
typedef struct {
    int score;      // 当前得分
    int game_over;  // 游戏是否结束
    int paused;     // 游戏是否暂停
    Difficulty difficulty;  // 难度级别
    int speed;      // 游戏速度
    Snake snake;    // 蛇的数据
    Food food;      // 食物的数据
    Obstacle obstacles[MAX_OBSTACLES];  // 障碍数组
    int obstacle_count;  // 障碍数量
    int last_obstacle_score;  // 上次添加障碍时的分数
} GameState;

// 函数声明
void init_snake(Snake* snake);
void move_snake(Snake* snake);
int check_collision(Snake* snake, GameState* game);
void generate_food(Food* food, Snake* snake, GameState* game);
void init_game(GameState* game, Difficulty difficulty);
void update_game(GameState* game);
int read_high_score();
void save_high_score(int score);
void add_obstacle(GameState* game);

#endif