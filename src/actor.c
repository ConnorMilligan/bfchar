#include "engine.h"

int actor_gen(Actor *actor) {
    actor->stats.strength = util_dice("3d6");
    actor->stats.intelligence= util_dice("3d6");
    actor->stats.wisdom = util_dice("3d6");
    actor->stats.dexterity = util_dice("3d6");
    actor->stats.constitution = util_dice("3d6");
    actor->stats.charisma = util_dice("3d6");

    //printf("%d\n%d\n%d\n%d\n%d\n%d\n\n", actor->stats.strength, actor->stats.intelligence, actor->stats.wisdom, actor->stats.dexterity, actor->stats.constitution, actor->stats.charisma);
}