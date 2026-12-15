#include "eyes.h"
#include "core/weights.h"

int eyes_init(Eyes *eyes) {
    eyes->tags = 0;
    eye_colors = weighted_pick(eye_colors);
}