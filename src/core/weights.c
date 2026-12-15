#include "weights.h"

#include <stdlib.h>

const char *weighted_pick(Weighted_List *wl) {
    int pick, total;

    total = 0;
    for (int i = 0; i < wl->size; i++) { total += wl->list[i].weight; }
    if (total <= 0) return NULL;

    pick = rand() % total;
    
    for (int i = 0; i < wl->size; i++) {
        if (pick < wl->list[i].weight) return wl->list[i].value;
        pick -= wl->list[i].weight;
    }

    // unreachable
    return NULL;
}