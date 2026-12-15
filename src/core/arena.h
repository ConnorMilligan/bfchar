#ifndef ARENA_H
#define ARENA_H

#include <stddef.h>

typedef struct {
    void *data;
    Block *next;
} Block;

typedef struct {
    Block data;
    size_t block_size;

    size_t size;
    size_t used;
} Arena;

int arena_init(Arena *arena, size_t min_block_size);
int arena_destroy(Arena *arena);
void *arena_alloc(Arena *arena, size_t size);

#endif // ARENA_H