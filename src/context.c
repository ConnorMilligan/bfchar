#include "engine.h"

int context_init(Context *ctx) {
    ctx->state = GAME;

    actor_gen(&ctx->actor);

    return 0;
}

int context_destroy(Context *ctx) {
    return 0;
}