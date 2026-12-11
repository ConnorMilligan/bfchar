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
    NEUT,
    MASC,
    FEM,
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

enum Heights {
    SMALL,
    SHORT,
    AVERAGE,
    TALL,
    TOWERING
};

enum Weights {
    SVELTE,
    THIN,
    NORMAL,
    PLUMP,
    PORTLY
};

enum Eye_colors {
    EYES_BLUE,
    EYES_BROWN,
    EYES_GREEN,
    EYES_GREY,
    EYES_HAZEL
};

enum Hair_colors {
    HAIR_BLACK,
    HAIR_BLONDE,
    HAIR_BROWN,
    HAIR_GINGER,
    HAIR_GREY
};

enum Hair_lengths {
    HAIR_BALD,
    HAIR_BUZZED,
    HAIR_LONG,
    HAIR_SHORT
};

enum Hair_styles {
    HAIR_BRAIDED,
    HAIR_CURLY,
    HAIR_MESSY,
    HAIR_STRAIGHT,
    HAIR_STRINGY,
    HAIR_WAVY
};

typedef struct {
    int min;
    int max;
} Range;

typedef struct {
    char name[16];
    uint8_t stats[6];
    int8_t mods[6];

    enum Gender gender;
    enum Race race;
    enum Class class;

    enum Heights height;
    enum Weights weight;
    uint16_t height_num;
    uint16_t weight_num;

    enum Eye_colors eye_color;

    enum Hair_colors hair_color;
    enum Hair_lengths hair_length;
    enum Hair_styles hair_style;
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