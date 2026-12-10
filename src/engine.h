#ifndef ENGINE_H
#define ENGINE_H

#include <curses.h>
#include <stdint.h>


enum EngineState {
    GAME,
    QUIT,
};

enum ColorPairs {
    CP_WHITE,
    CP_RED,
    CP_GREEN,
    CP_YELLOW,
    CP_BLUE,
    CP_MAGENTA,
    CP_CYAN
};

enum Stats {
    STRENGTH,
    INTELLIGENCE,
    WISDOM,
    DEXTERITY,
    CONSTITUTION,
    CHARISMA
};

enum Gender {
    MASC,
    FEM,
    NEUT
};

enum Race {
    DWARF,
    ELF,
    HALFLING,
    HUMAN
};

enum Class {
    CLERIC,
    FIGHTER,
    MAGE,
    THIEF,
    ADVENTURER
};

typedef struct {
    char name[16];
    uint8_t stats[6];
    int8_t mods[6];

    enum Gender gender;
    enum Race race;
    enum Class class;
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