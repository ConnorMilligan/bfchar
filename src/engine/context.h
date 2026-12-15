#ifndef CONTEXT_H
#define CONTEXT_H

#include "actor/actor.h"

enum EngineState {
    GAME,
    QUIT,
};

typedef struct {
    enum EngineState state;

    Actor actor;
} Context;

int context_init(Context *ctx);
int context_destroy(Context *ctx);

#endif // CONTEXT_H