#ifndef ARENA_H
#define ARENA_H

#include <stddef.h>

#define ARENA_DEFAULT_BLOCK_SIZE (1u << 20) //1MB

typedef struct Block Block;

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