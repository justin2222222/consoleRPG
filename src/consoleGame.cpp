#include "consoleGame.hpp"

#define MAX_LINES 41
#define MAX_COLS  160

void enforce_max_size(void) {
    int current_lines = LINES;
    int current_cols = COLS;

    int target_lines = (current_lines > MAX_LINES) ? MAX_LINES : current_lines;
    int target_cols = (current_cols > MAX_COLS) ? MAX_COLS : current_cols;

    if (current_lines > MAX_LINES || current_cols > MAX_COLS) {
        // Request pdcurses to resize terminal buffer/window
        resize_term(target_lines, target_cols);
        clear();
    }
}

int main()
{
    setlocale(LC_ALL, "");

    initscr();

#ifdef PDC_WIDE
    printw("PDC_WIDE is active\n");
#endif
#ifdef PDC_FORCE_UTF8
    printw("PDC_FORCE_UTF8 is active\n");
#endif

    mousemask(BUTTON1_CLICKED, nullptr);
    cbreak();
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    curs_set(0);

    enforce_max_size();

    if (has_colors()) {
        start_color();
        use_default_colors();

        int colorID = 0;
        for (int i = 0; i < 16; ++i) {
            for (int j = 0; j < 16; j++) {
                init_pair(colorID + 1, i, j);
                colorID++;
            };   
        }
    }
    else {
        printw("No color supported :(");
    }

    gameManager manager;
    setupAndUtility util(manager);
    manager.startGame();

    endwin();
    return 0;
}


