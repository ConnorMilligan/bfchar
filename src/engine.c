#include "engine.h"

#include <time.h>
#include <stdlib.h>

int engine_init(Context *ctx) {
    context_init(ctx);

    srand((unsigned)time(NULL));

    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);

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
        draw_actor(&ctx->actor);
        actor_gen(&ctx->actor);
    }

    return 0;
}

int engine_destroy(Context *ctx) {
    context_destroy(ctx);

    endwin();

    return 0;
}