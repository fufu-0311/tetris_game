#include "tetris.h"

int main() {
    GameState game;
    Block current;
    int ch;
    int fall_counter = 0;
    const int fall_speed = 20;
    
    srand(time(NULL));
    
    init_game(&game);
    init_block(&current);
    init_display();
    
    if (has_colors()) {
        start_color();
        init_pair(1, COLOR_CYAN, COLOR_BLACK);
        init_pair(2, COLOR_YELLOW, COLOR_BLACK);
        init_pair(3, COLOR_MAGENTA, COLOR_BLACK);
        init_pair(4, COLOR_GREEN, COLOR_BLACK);
        init_pair(5, COLOR_RED, COLOR_BLACK);
        init_pair(6, COLOR_BLUE, COLOR_BLACK);
        init_pair(7, COLOR_WHITE, COLOR_BLACK);
    }
    
    while (!game.game_over) {
        ch = getch();
        switch (ch) {
            case 'a': case 'A': move_block(&game, &current, -1, 0); break;
            case 'd': case 'D': move_block(&game, &current, 1, 0); break;
            case 's': case 'S': move_block(&game, &current, 0, 1); break;
            case 'w': case 'W': rotate_block(&game, &current); break;
            case 'q': case 'Q': game.game_over = 1; break;
        }
        
        fall_counter++;
        if (fall_counter >= fall_speed) {
            fall_counter = 0;
            
            if (!move_block(&game, &current, 0, 1)) {
                lock_block(&game, &current);
                clear_lines(&game);
                init_block(&current);
                
                if (is_game_over(&game, &current)) {
                    game.game_over = 1;
                }
            }
        }
        
        draw_game(&game, &current);
        usleep(10000);
    }
    
    draw_game(&game, &current);
    mvprintw(HEIGHT + 2, 2, "游戏结束！");
    refresh();
    timeout(-1);
    getch();
    
    cleanup_display();
    return 0;
}
