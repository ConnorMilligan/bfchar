#include "engine.h"

int actor_gen(Actor *actor) {
    for (int i = 0; i < 6; i++) {
        actor->stats[i] = util_dice("3d6");
    }

    actor_populate_mods(actor);

    return 0;
}

int actor_populate_mods(Actor *actor) {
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
}