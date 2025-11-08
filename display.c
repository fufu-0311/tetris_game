#include "tetris.h"

void init_display() {
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    timeout(100);
}

void cleanup_display() {
    endwin();
}

void draw_block(const Block *block) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        for (int j = 0; j < BLOCK_SIZE; j++) {
            if (block->shape[i][j]) {
                int x = (block->x + j) * 2 + 2;
                int y = block->y + i + 1;
                
                if (y >= 1 && x >= 2) {
                    mvprintw(y, x, "[]");
                }
            }
        }
    }
}

void draw_board(const GameState *game) {
    for (int y = 0; y <= HEIGHT; y++) {
        mvprintw(y, 0, "#");
        mvprintw(y, (WIDTH + 1) * 2, "#");
    }
    for (int x = 0; x <= WIDTH * 2 + 2; x += 2) {
        mvprintw(HEIGHT, x, "#");
    }
    
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (game->board[y][x]) {
                mvprintw(y + 1, x * 2 + 2, "[]");
            }
        }
    }
}

void draw_game(const GameState *game, const Block *block) {
    clear();
    
   
    
    draw_board(game);
    draw_block(block);
    
    mvprintw(2, WIDTH * 2 + 6, "Controls:");
    mvprintw(3, WIDTH * 2 + 6, "A - Move Left");
    mvprintw(4, WIDTH * 2 + 6, "D - Move Right");
    mvprintw(5, WIDTH * 2 + 6, "S - Move Down");
    mvprintw(6, WIDTH * 2 + 6, "W - Rotate");
    mvprintw(7, WIDTH * 2 + 6, "Q - Quit");
    
    mvprintw(9, WIDTH * 2 + 6, "Status: %s", 
             game->game_over ? "game over" : "playing");
    
    refresh();
}
