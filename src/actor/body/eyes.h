#ifndef EYES_H
#define EYES_H

#include "core/weights.h"

typedef struct {
    const char *color;

    unsigned tags;
} Eyes;

extern const Weighted_List eye_colors;

int eyes_init(Eyes *eyes);

#endif //EYES_H