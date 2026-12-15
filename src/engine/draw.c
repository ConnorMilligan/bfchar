#include "engine.h"

#include <curses.h>

static char *pronoun[] = {
    "They",
    "Their",
    "He",
    "His",
    "She",
    "Her",
};

static char *subject_tense[] = {
    "is",
    "are"
};

static char *race[] = {
    "Dwarf",
    "Elf",
    "Halfling",
    "Human"
};

static char *race_descriptor[] = {
    "a short creature fond of drink and gems", // Dwarf
    "a tall, mysterious woodland resident", // Elf
    "an unassuming yet dependable folk", // Halfling
    "a proud folk, prone to ambition" // Human
};

static char *class[] = {
    "Cleric",
    "Fighter",
    "Mage",
    "Thief",
    "Adventurer"
};

static char *height[] = {
    "small",
    "short",
    "average",
    "tall",
    "towering"
};

static char *weight[] = {
    "svelte",
    "thin",
    "average",
    "plump",
    "portly"
};

static char *eye_color[] = {
    "blue",
    "brown",
    "green",
    "grey",
    "hazel"
};

static char *hair_color[] = {
    "black",
    "blonde",
    "brown",
    "ginger",
    "grey"
};

static char *hair_length[] = {
    "bald",
    "buzzed",
    "long",
    "short"
};

static char *hair_style[] = {
    "braided",
    "curly",
    "messy",
    "straight",
    "stringy",
    "wavy"
};

int draw_actor(Actor *actor) {
    int stat_x, stat_y;
    int bio_x, bio_y;

    // STAT DRAWING
    stat_x = 1;
    stat_y = 3;

    attrset(A_BOLD);
    mvaddstr(1, 1, actor->name);
    attrset(COLOR_PAIR(CP_WHITE));

    mvprintw(2, 1, "%s %s", race[actor->race], class[actor->class]);

    mvprintw(stat_y + 1, stat_x + 1, "STR: %d", actor->stats[STRENGTH]);
    mvprintw(stat_y + 2, stat_x + 1, "INT: %d", actor->stats[INTELLIGENCE]);
    mvprintw(stat_y + 3, stat_x + 1, "WIS: %d", actor->stats[WISDOM]);
    mvprintw(stat_y + 4, stat_x + 1, "DEX: %d", actor->stats[DEXTERITY]);
    mvprintw(stat_y + 5, stat_x + 1, "CON: %d", actor->stats[CONSTITUTION]);
    mvprintw(stat_y + 6, stat_x + 1, "CHA: %d", actor->stats[CHARISMA]);

    // Draw the mods
    for (int i = 0; i < 6; i++) {
        if (actor->mods[i] < 0) {
            attrset(COLOR_PAIR(CP_RED) | A_BOLD);
            mvprintw(stat_y + 1 + i, stat_x + 9, "%d", actor->mods[i]);
            attrset(COLOR_PAIR(CP_WHITE));
        } else if (actor->mods[i] > 0) {
            attrset(COLOR_PAIR(CP_GREEN) | A_BOLD);
            mvprintw(stat_y + 1 + i, stat_x + 9, "+%d", actor->mods[i]);
            attrset(COLOR_PAIR(CP_WHITE));
        }
    }

    // BIO DRAWING
    bio_x = 20;
    bio_y = 5;

    mvprintw(bio_y, bio_x, "%s %s a %s, %s.", 
        pronoun[actor->gender * 2], 
        subject_tense[actor->gender ? 0 : 1],
        race[actor->race],
        race_descriptor[actor->race]);

    mvprintw(bio_y + 1, bio_x, "%s %s of %s stature, standing at %dcm and %s, weighing %dkg.", 
        pronoun[actor->gender * 2], 
        subject_tense[actor->gender ? 0 : 1],
        height[actor->height],
        actor->height_num,
        weight[actor->weight],
        actor->weight_num);

    mvprintw(bio_y + 2, bio_x, "%s eyes are %s.", 
        pronoun[actor->gender * 2 + 1], 
        eye_color[actor->eye_color]);

    if (actor->hair_length == HAIR_BALD) {
        mvprintw(bio_y + 3, bio_x, "%s %s bald.", 
        pronoun[actor->gender * 2],
        subject_tense[actor->gender ? 0 : 1]);
    } else {
        mvprintw(bio_y + 3, bio_x, "%s %s, %s hair is %s.", 
        pronoun[actor->gender * 2 + 1], 
        hair_length[actor->hair_length],
        hair_style[actor->hair_style],
        hair_color[actor->hair_color]);
    }


    return 0;
}