#ifndef TETRIS_H
#define TETRIS_H

#include <ncurses.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 10
#define HEIGHT 20
#define BLOCK_SIZE 4

typedef struct {
    int board[HEIGHT][WIDTH];
    int score;
    int game_over;
} GameState;

typedef struct {
    int shape[BLOCK_SIZE][BLOCK_SIZE];
    int x, y;
    int type;
} Block;

extern const int SHAPES[7][4][4];

void init_game(GameState *game);
void init_block(Block *block);
int move_block(GameState *game, Block *block, int dx, int dy);
int rotate_block(GameState *game, Block *block);
int check_collision(const GameState *game, const Block *block);
void lock_block(GameState *game, const Block *block);
int clear_lines(GameState *game);
int is_game_over(const GameState *game, const Block *block);
void init_display();
void cleanup_display();
void draw_game(const GameState *game, const Block *block);

#endif
