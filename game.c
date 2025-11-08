#include "tetris.h"

void init_game(GameState *game) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            game->board[y][x] = 0;
        }
    }
    game->score = 0;
    game->game_over = 0;
}

int clear_lines(GameState *game) {
    int lines_cleared = 0;
    
    for (int y = HEIGHT - 1; y >= 0; y--) {
        int line_full = 1;
        
        for (int x = 0; x < WIDTH; x++) {
            if (!game->board[y][x]) {
                line_full = 0;
                break;
            }
        }
        
        if (line_full) {
            lines_cleared++;
            for (int ny = y; ny > 0; ny--) {
                for (int x = 0; x < WIDTH; x++) {
                    game->board[ny][x] = game->board[ny-1][x];
                }
            }
            for (int x = 0; x < WIDTH; x++) {
                game->board[0][x] = 0;
            }
            y++;
        }
    }
    
    return lines_cleared;
}

int is_game_over(const GameState *game, const Block *block) {
    return check_collision(game, block) && block->y == 0;
}
