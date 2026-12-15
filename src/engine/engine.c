#include "engine.h"

#include "context.h"

#include <time.h>
#include <stdlib.h>
#include <curses.h>

int engine_init(Context *ctx) {
    context_init(ctx);

    srand((unsigned)time(NULL));

    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);

    if (has_colors()) {
        start_color();
        init_pair(0, COLOR_WHITE, COLOR_BLACK);
        init_pair(1, COLOR_RED, COLOR_BLACK);
        init_pair(2, COLOR_GREEN, COLOR_BLACK);
        init_pair(3, COLOR_YELLOW, COLOR_BLACK);
        init_pair(4, COLOR_BLUE, COLOR_BLACK);
        init_pair(5, COLOR_MAGENTA, COLOR_BLACK);
        init_pair(6, COLOR_CYAN, COLOR_BLACK);
    }

    attron(CP_WHITE);

    return 0;
}

int engine_update(Context *ctx) {
    int c;

    refresh();
    c = getch();
    erase();

    if (c == 'q') {
        ctx->state = QUIT;
    } else {

        actor_gen(&ctx->actor);
        draw_actor(&ctx->actor);

    }

    return 0;
}

int engine_destroy(Context *ctx) {
    context_destroy(ctx);

    attroff(CP_WHITE);
    endwin();

    return 0;
}