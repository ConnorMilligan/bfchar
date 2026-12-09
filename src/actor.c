#include "engine.h"

#include <string.h>
#include <stdlib.h>

static int actor_populate_mods(Actor *actor);
static int actor_gen_race(Actor *actor);

int actor_gen(Actor *actor) {
    strcpy(actor->name, "Actor");

    for (int i = 0; i < 6; i++) {
        actor->stats[i] = util_dice("3d6");
    }

    actor_populate_mods(actor);
    actor_gen_race(actor);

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
    int race;

    for (;;) {
        race = (rand() % 4);

        switch (race) {
            case DWARF:
                if (actor->stats[CONSTITUTION] > 9 &&
                    actor->stats[CHARISMA]     < 17) {
                        actor->race = DWARF;
                        return 0;
                    }
                break;

            case ELF:
                if (actor->stats[INTELLIGENCE] > 9 &&
                    actor->stats[CONSTITUTION] < 17) {
                        actor->race = ELF;
                        return 0;
                }
                break;

            case HALFLING:
                if (actor->stats[DEXTERITY] > 9 &&
                    actor->stats[STRENGTH]  < 17) {
                        actor->race = HALFLING;
                        return 0;
                }
                break;
    
            // Default case is Human
            default:
                actor->race = HUMAN;
                return 0;
                break;
        }
    }

    return 1;
}