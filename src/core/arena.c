#include "arena.h"

#include <stdlib.h>

struct Block {
    char *data;

    size_t used;

    struct Block *prev;
};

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
        .data = (char *) (scratch + 1),
        .used = 0,
        .prev = arena->curr
    };

    // Stick the block in the chain
    arena->curr = scratch;

    // update size
    arena->size += arena->block_size;

    return 0;
}

int arena_init(Arena *arena, size_t min_block_size) {
    size_t block_size;

    block_size = (min_block_size == 0) ? ARENA_DEFAULT_BLOCK_SIZE : min_block_size;

    arena->curr = NULL;
    arena->used = arena->size = 0;
    arena->block_size = block_size;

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

    // Makes sure the block isn't null
    if (arena->curr == NULL)
        return NULL;

    // Grow the arena if insufficient space
    if (arena->curr->used + size > arena->block_size)
        if (arena_grow(arena) != 0)
            return NULL;

    allocation = arena->curr->data + arena->curr->used;
    arena->used += size;
    arena->curr->used += size;

    return allocation;
}