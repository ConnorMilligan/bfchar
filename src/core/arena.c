#include "arena.h"

#include <stdlib.h>
#include <memory.h>

#define ARENA_DEFAULT_BLOCK_SIZE (1u << 20) //1MB

static int arena_grow(Arena *arena) {
    void *ptr;
    Block *scratch;
    
    // Build the space we need
    ptr = malloc(sizeof(Block) + arena->block_size);

    // Make sure we allocated
    if (ptr == NULL)
        return 1;

    // Give the first part of the space to the block
    scratch = ptr;

    // Throw the data into there
    *scratch = (Block) {
        .used = 0,
        .prev = NULL
    };
    // Let the rest of the allocated block be the data.
    scratch->data = scratch + 1;


    // Stick the block in the chain
    scratch->prev = arena->curr;
    arena->curr = scratch;

    return 0;
}

int arena_init(Arena *arena, size_t min_block_size) {
    size_t block_size;

    block_size = (min_block_size == 0) ? ARENA_DEFAULT_BLOCK_SIZE : min_block_size;

    arena->curr = NULL;
    arena->used = 0;
    arena->block_size = arena->size = block_size;

    // Build the first block of the arena
    return arena_grow(arena);
}

int arena_destroy(Arena *arena) {
    Block *prev;
    arena->used = 0;
    arena->size = 0;

    while (arena->curr != NULL) {
        prev = arena->curr->prev;
        free(arena->curr);
        arena->curr = prev;
    }

    return 0;
}

void *arena_alloc(Arena *arena, size_t size) {
    void *allocation;

    // Return null if the size is larger than the block
    if (arena->block_size < size)
        return NULL;

    // Grow the arena if insufficient space
    if (arena->curr->used + size > arena->block_size) {
        arena_grow(arena);
    }

    // TODO
    allocation = arena->ptr + arena->used;
    arena->used += size;

    return allocation;
}