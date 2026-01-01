#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>

typedef struct {
    uint8_t* base;
    size_t capacity;
    size_t offset;
} Arena;

Arena arena_create(size_t capacity) {
    Arena a;
    a.base = malloc(capacity);
    a.capacity = capacity;
    a.offset = 0;
    return a;
}

void* arena_alloc(Arena* a, size_t size) {
    if (a->offset + size > a->capacity) {
        return NULL; // out of memory
    }
    void* ptr = a->base + a->offset;
    a->offset += size;
    return ptr;
}

void arena_reset(Arena* a) {
    a->offset = 0;
}

void arena_destroy(Arena* a) {
    free(a->base);
    a->base = NULL;
    a->capacity = 0;
    a->offset = 0;
}

int main() {
    Arena arena = arena_create(1024); // 1 KB arena

    int* x = arena_alloc(&arena, sizeof(int));
    *x = 42;

    char* msg = arena_alloc(&arena, 20);
    strcpy(msg, "Hello world from arena!");

    printf("%d\n", *x);
    printf("%s\n", msg);

    // Free all in arena
    arena_reset(&arena);

    arena_destroy(&arena);
    return 0;
}

