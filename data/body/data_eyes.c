#include "core/weights.h"
#include "core/util.h"

const Weighted eye_color_entries[] = {
    { "brown",  COMMON },
    { "blue",   COMMON },
    { "green",  UNCOMMON },
    { "hazel",  UNCOMMON },
    { "grey",   UNCOMMON },
    { "amber",  RARE },
    { "violet", RARE }
};

const Weighted_List eye_colors = { eye_color_entries, COUNTOF(eye_color_entries) };