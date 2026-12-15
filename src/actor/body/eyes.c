#include "eyes.h"
#include "core/weights.h"

int eyes_init(Eyes *eyes) {
    eyes->tags = 0;
    eyes->color = weighted_pick(&eye_colors);

    return 0;
}