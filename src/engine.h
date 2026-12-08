#ifndef ENGINE_H
#define ENGINE_H

#include <curses.h>
#include <stdint.h>

enum EngineState {
    GAME,
    QUIT,
};

typedef struct {
    uint8_t strength;
    uint8_t intelligence;
    uint8_t wisdom;
    uint8_t dexterity;
    uint8_t constitution;
    uint8_t charisma;
} Stats;

typedef struct {
    Stats stats;
} Actor;

typedef struct {
    enum EngineState state;

    Actor actor;
} Context;

int engine_init(Context *ctx);
int engine_update(Context *ctx);
int engine_destroy(Context *ctx);

int context_init(Context *ctx);
int context_destroy(Context *ctx);

int draw_actor(Actor *actor);

int actor_gen(Actor *actor);

int util_dice(char* roll);

#endif // ENGINE_H