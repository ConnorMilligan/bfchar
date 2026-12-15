#include "arena.h"

#include <stdlib.h>

#define ARENA_DEFAULT_BLOCK_SIZE (1u << 20) //1MB

static int arena_grow(Arena *arena) {
    Block curr;

    curr = arena->data;
    while (curr.next != NULL) {
        if (curr.next == NULL) {
            arena->data.data = malloc(arena->block_size);
            arena->size += arena->block_size;

            return 0;
        }
    }

    // Unreachable... I hope
    return 1;
}

int arena_init(Arena *arena, size_t min_block_size) {
    arena->used = 0;
    arena->size = 0;
    arena->block_size = 0;
    if (min_block_size == 0) arena->size = ARENA_DEFAULT_BLOCK_SIZE;

    // Push first block
    arena->data.next = NULL;
    arena_grow(arena);

    if (arena->data.data == NULL)
        return 1;

    return 0;
}

int arena_destroy(Arena *arena) {
    Block curr;

    arena->used = 0;
    arena->size = 0;

    curr = arena->data;
    while (curr.next != NULL) {
        free(curr.data);
        curr = curr.next;
    }

    return 0;
}

void *arena_alloc(Arena *arena, size_t size) {
    void *allocation;

    if (arena->used + size > arena->size) {
        arena_grow(arena);
    }

    // TODO
    allocation = arena->ptr + arena->used;
    arena->used += size;

    return allocation;
}