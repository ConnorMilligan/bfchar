#include "engine.h"

int draw_actor(Actor *actor) {
    mvprintw(1, 0, "STR: %d", actor->stats.strength);
    mvprintw(2, 0, "INT: %d", actor->stats.intelligence);
    mvprintw(3, 0, "WIS: %d", actor->stats.wisdom);
    mvprintw(4, 0, "DEX: %d", actor->stats.dexterity);
    mvprintw(5, 0, "CON: %d", actor->stats.constitution);
    mvprintw(6, 0, "CHA: %d", actor->stats.charisma);


    return 0;
}