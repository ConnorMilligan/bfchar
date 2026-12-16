#ifndef ARENA_H
#define ARENA_H

#include <stddef.h>

typedef struct Block {
    void *data;

    size_t used;

    struct Block *prev;
} Block;

typedef struct {
    Block *curr;

    size_t block_size;

    size_t size;
    size_t used;
} Arena;

int arena_init(Arena *arena, size_t min_block_size);
int arena_destroy(Arena *arena);
void *arena_alloc(Arena *arena, size_t size);

#endif // ARENA_H