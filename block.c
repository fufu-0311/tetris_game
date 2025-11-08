#include "tetris.h"

const int SHAPES[7][4][4] = {
    {{0,0,0,0}, {1,1,1,1}, {0,0,0,0}, {0,0,0,0}},
    {{0,0,0,0}, {0,1,1,0}, {0,1,1,0}, {0,0,0,0}},
    {{0,0,0,0}, {0,1,0,0}, {1,1,1,0}, {0,0,0,0}},
    {{0,0,0,0}, {0,1,1,0}, {1,1,0,0}, {0,0,0,0}},
    {{0,0,0,0}, {1,1,0,0}, {0,1,1,0}, {0,0,0,0}},
    {{0,0,0,0}, {1,0,0,0}, {1,1,1,0}, {0,0,0,0}},
    {{0,0,0,0}, {0,0,1,0}, {1,1,1,0}, {0,0,0,0}}
};

void init_block(Block *block) {
    block->type = rand() % 7;
    block->x = WIDTH / 2 - 2;
    block->y = 0;
    
    for (int i = 0; i < BLOCK_SIZE; i++) {
        for (int j = 0; j < BLOCK_SIZE; j++) {
            block->shape[i][j] = SHAPES[block->type][i][j];
        }
    }
}

int check_collision(const GameState *game, const Block *block) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        for (int j = 0; j < BLOCK_SIZE; j++) {
            if (block->shape[i][j]) {
                int board_x = block->x + j;
                int board_y = block->y + i;
                
                if (board_x < 0 || board_x >= WIDTH || board_y >= HEIGHT) {
                    return 1;
                }
                
                if (board_y >= 0 && game->board[board_y][board_x]) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

int move_block(GameState *game, Block *block, int dx, int dy) {
    block->x += dx;
    block->y += dy;
    
    if (check_collision(game, block)) {
        block->x -= dx;
        block->y -= dy;
        return 0;
    }
    return 1;
}

int rotate_block(GameState *game, Block *block) {
    int temp_shape[BLOCK_SIZE][BLOCK_SIZE];
    
    for (int i = 0; i < BLOCK_SIZE; i++) {
        for (int j = 0; j < BLOCK_SIZE; j++) {
            temp_shape[i][j] = block->shape[i][j];
        }
    }
    
    for (int i = 0; i < BLOCK_SIZE; i++) {
        for (int j = 0; j < BLOCK_SIZE; j++) {
            block->shape[j][BLOCK_SIZE-1-i] = temp_shape[i][j];
        }
    }
    
    if (check_collision(game, block)) {
        for (int i = 0; i < BLOCK_SIZE; i++) {
            for (int j = 0; j < BLOCK_SIZE; j++) {
                block->shape[i][j] = temp_shape[i][j];
            }
        }
        return 0;
    }
    return 1;
}

void lock_block(GameState *game, const Block *block) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        for (int j = 0; j < BLOCK_SIZE; j++) {
            if (block->shape[i][j]) {
                int board_x = block->x + j;
                int board_y = block->y + i;
                
                if (board_y >= 0 && board_x >= 0 && board_x < WIDTH) {
                    game->board[board_y][board_x] = 1;
                }
            }
        }
    }
}
