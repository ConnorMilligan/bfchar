#include "engine/engine.h"
#include "core/util.h"

#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

// Heights in cm
static Range heights[] = {
    {140, 150}, // Small
    {150, 160}, // Short
    {160, 170}, // Average
    {170, 180}, // Tall
    {180, 190}  // Towering
};

// weights in kg
static Range weights[] = {
    {45, 55},  // Svelte
    {55, 65},  // Thin
    {65, 80},  // Normal
    {80, 90},  // Plump
    {90, 100}, // Portly
};

static float gender_factor[] = {
    1.0, // Neut
    1.2, // Masc
    0.8  // Fem
};

static float race_factor[] = {
    0.6, // Dwarf
    1.4, // Elf
    0.5, // Halfling
    1.0  // Human
};

static int actor_populate_mods(Actor *actor);
static int actor_gen_race(Actor *actor);
static int actor_gen_class(Actor *actor);
static bool actor_race_valid(Actor *actor, enum Race race);
static bool actor_class_valid(Actor *actor, enum Class class);
static int actor_gen_body(Actor *actor);

int actor_gen(Actor *actor) {
    strcpy(actor->name, "Actor");

    for (int i = 0; i < 6; i++) {
        actor->stats[i] = util_dice("3d6");
    }
    actor_populate_mods(actor);
    actor->gender = rand() % 3;

    actor_gen_race(actor);
    actor_gen_class(actor);
    actor_gen_body(actor);

    return 0;
}

static int actor_populate_mods(Actor *actor) {
    for (int i = 0; i < 6; i++) {
        if (actor->stats[i] == 3) {
            actor->mods[i] = -3;
        } else if (actor->stats[i] >= 4 && actor->stats[i] <= 5) {
            actor->mods[i] = -2;
        } else if (actor->stats[i] >= 6 && actor->stats[i] <= 8) {
            actor->mods[i] = -1;
        } else if (actor->stats[i] >= 13 && actor->stats[i] <= 15) {
            actor->mods[i] = 1;
        } else if (actor->stats[i] >= 16 && actor->stats[i] <= 17) {
            actor->mods[i] = 2;
        } else if (actor->stats[i] == 18) {
            actor->mods[i] = 2;
        } else {
            actor->mods[i] = 0;
        }
    }

    return 0;
}

static int actor_gen_race(Actor *actor) {
    enum Race race;

    for (;;) {
        race = (rand() % 4);

        if (actor_race_valid(actor, race)) {
            actor->race = race;
            return 0;
        }
    }

    return 1;
}

static int actor_gen_class(Actor *actor) {
    enum Class class;
    uint8_t count = 0;

    for (;;) {
        class = (rand() % 4);
        count++;

        // Emergency case if all classes are invalid
        if (count > 8) {
            actor->class = ADVENTURER;
            return 0;
        }

        if (actor_class_valid(actor, class)) {
            actor->class = class;
            return 0;
        }
    }

    return 1;
}

static bool actor_race_valid(Actor *actor, enum Race race) {
    switch (race) {
        case DWARF:
            return (actor->stats[CONSTITUTION] > 9 &&
                actor->stats[CHARISMA] < 17);
        case ELF:
            return (actor->stats[INTELLIGENCE] > 9 &&
                actor->stats[CONSTITUTION] < 17);
        case HALFLING:
            return (actor->stats[DEXTERITY] > 9 &&
                actor->stats[STRENGTH] < 17);
        // Human default
        default:
            return true;
    }
}

static bool actor_class_valid(Actor *actor, enum Class class) {
    switch (class) {
        case CLERIC:
            return (actor->stats[WISDOM] > 9);
        case FIGHTER:
            return (actor->stats[STRENGTH] > 9);
        case MAGE:
            return (actor->stats[INTELLIGENCE] > 9 &&
                actor->race != DWARF &&
                actor->race != HALFLING);
        case THIEF:
            return (actor->stats[DEXTERITY] > 9);
        default:
            return false;
    }
}

static int actor_gen_body(Actor *actor) {
    // First determine height.
    actor->height = rand() % 4;

    // Find a height within a range
    actor->height_num = rand() % 
        (heights[actor->height].max - heights[actor->height].min - 1) 
        + heights[actor->height].min;

    // Now apply the factors
    actor->height_num = actor->height_num
        * gender_factor[actor->gender]
        * race_factor[actor->race];
    
    // Same for weight
    actor->weight = rand() % 4;

    actor->weight_num = rand() % 
        (weights[actor->weight].max - weights[actor->weight].min - 1) 
        + weights[actor->weight].min;

    // Now apply the factors
    actor->weight_num = actor->weight_num
        * gender_factor[actor->gender]
        * race_factor[actor->race];
    
    // Eyes
    actor->eye_color = rand() % 4;
    
    // Hair
    actor->hair_color = rand() % 4;
    actor->hair_length = rand() % 3;
    actor->hair_style = rand() % 5;
    
    return 0;
}

