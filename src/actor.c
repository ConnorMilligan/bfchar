#include "engine.h"

#include <string.h>
#include <stdlib.h>

static int actor_populate_mods(Actor *actor);
static int actor_gen_race(Actor *actor);
static int actor_gen_class(Actor *actor);
static bool actor_race_valid(Actor *actor, enum Race race);
static bool actor_class_valid(Actor *actor, enum Class class);


int actor_gen(Actor *actor) {
    strcpy(actor->name, "Actor");

    for (int i = 0; i < 6; i++) {
        actor->stats[i] = util_dice("3d6");
    }
    actor_populate_mods(actor);
    actor->gender = rand() % 3;

    actor_gen_race(actor);
    actor_gen_class(actor);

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
    uint8_t count;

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
