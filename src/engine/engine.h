#ifndef ENGINE_H
#define ENGINE_H

#include "engine/context.h"

enum ColorPairs {
    CP_WHITE,
    CP_RED,
    CP_GREEN,
    CP_YELLOW,
    CP_BLUE,
    CP_MAGENTA,
    CP_CYAN
};

int engine_init(Context *ctx);
int engine_update(Context *ctx);
int engine_destroy(Context *ctx);

int draw_actor(Actor *actor);

int actor_gen(Actor *actor);

#endif // ENGINE_H