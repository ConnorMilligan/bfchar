#ifndef WEIGHTS_H
#define WEIGHTS_H

#include <stddef.h>

enum { RARE = 1, UNCOMMON = 5, COMMON = 20 };

typedef struct {
    const char *value;
    int weight;
} Weighted;

typedef struct {
    const Weighted *list;
    const size_t size;
} Weighted_List;

const char *weighted_pick(const Weighted_List *list);

#endif // WEIGHTS_H