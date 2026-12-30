#include <common.h>

typedef struct Chunk {
    u32 status;
    u32 size;
    struct Chunk *prev;
    struct Chunk *next;
} Chunk;

typedef struct Heap {
    void *base;
    u32 pad;
    u32 size;
    Chunk *freeList;
} Heap;

extern s32 OSDisableInterrupts(void);
extern s32 OSRestoreInterrupts(s32 level);

static Heap __heaps[8];

s32 iosCreateHeap(void *ptr, u32 size);
void *__iosAlloc(s32 id, u32 size, u32 alignment);
void *iosAllocAligned(s32 id, u32 size, u32 alignment);
s32 iosFree(s32 id, void *ptr);

s32 iosCreateHeap(void *ptr, u32 size) {
    s32 id = -4;
    s32 enabled = OSDisableInterrupts();
    if (((u32)ptr & 31) != 0) {
        goto finish;
    }
    for (id = 0; id < 8; id++) {
        if (__heaps[id].base == NULL) {
            break;
        }
    }
    if (id == 8) {
        id = -5;
        goto finish;
    }
    {
        Heap *h = &__heaps[id];
        h->base = ptr;
        h->size = size;
        h->freeList = (Chunk *)ptr;
        h->freeList->status = 0xBABE0000;
        h->freeList->size = size - sizeof(Chunk);
        h->freeList->prev = NULL;
        h->freeList->next = NULL;
    }

finish:
    OSRestoreInterrupts(enabled);
    return id;
}

void *__iosAlloc(s32 id, u32 size, u32 alignment) {
    void *rv = NULL;
    s32 enabled = OSDisableInterrupts();
    Heap *h;
    Chunk *c, *best;
    u32 pad;

    if (size == 0 || alignment == 0 || (alignment & (alignment - 1)) != 0) {
        goto finish;
    }
    if (alignment < 32) {
        alignment = 32;
    }
    size = (size + 31) & ~31u;

    if (id < 0 || id >= 8 || __heaps[id].base == NULL) {
        rv = NULL;
        goto finish;
    }
    h = &__heaps[id];

    best = NULL;
    for (c = h->freeList; c != NULL; c = c->next) {
        pad = (alignment - (((u32)c + sizeof(Chunk)) & (alignment - 1))) & (alignment - 1);
        if (c->size == size && pad == 0) {
            best = c;
            break;
        }
        if (c->size >= size + pad) {
            if (best == NULL || c->size < best->size) {
                best = c;
            }
        }
    }

    if (best == NULL) {
        goto finish;
    }

    pad = (alignment - (((u32)best + sizeof(Chunk)) & (alignment - 1))) & (alignment - 1);
    if (best->size > size + pad + sizeof(Chunk)) {
        Chunk *rem = (Chunk *)((u8 *)best + size + pad + sizeof(Chunk));
        rem->status = 0xBABE0000;
        rem->size = best->size - size - pad - sizeof(Chunk);
        rem->next = best->next;
        if (rem->next != NULL) {
            rem->next->prev = rem;
        }
        best->next = rem;
        best->size = size + pad;
    }

    best->status = 0xBABE0001;
    if (best->prev != NULL) {
        best->prev->next = best->next;
    } else {
        h->freeList = best->next;
    }
    if (best->next != NULL) {
        best->next->prev = best->prev;
    }
    best->next = NULL;
    best->prev = NULL;

    rv = (void *)((u32)best + pad + sizeof(Chunk));
    if (pad != 0) {
        Chunk *hdr = (Chunk *)((u8 *)rv - sizeof(Chunk));
        hdr->status = 0xBABE0002;
        hdr->prev = best;
    }

finish:
    OSRestoreInterrupts(enabled);
    return rv;
}

void *iosAllocAligned(s32 id, u32 size, u32 alignment) {
    return __iosAlloc(id, size, alignment);
}

s32 iosFree(s32 id, void *ptr) {
    s32 rv = -4;
    s32 enabled = OSDisableInterrupts();
    Heap *h;
    Chunk *c, *curr;

    if (ptr == NULL) {
        goto finish;
    }
    if (id < 0 || id >= 8 || __heaps[id].base == NULL) {
        rv = -4;
        goto finish;
    }
    h = &__heaps[id];
    if ((u8 *)ptr < (u8 *)h->base + sizeof(Chunk) || (u8 *)ptr > (u8 *)h->base + h->size) {
        goto finish;
    }

    c = (Chunk *)((u8 *)ptr - sizeof(Chunk));
    if (c->status == 0xBABE0002) {
        c = c->prev;
    }
    if (c->status != 0xBABE0001) {
        goto finish;
    }
    c->status = 0xBABE0000;

    for (curr = h->freeList; curr != NULL; curr = curr->next) {
        if (curr->next == NULL || curr->next > c) {
            break;
        }
    }

    if (curr != NULL && c > curr) {
        c->prev = curr;
        c->next = curr->next;
        curr->next = c;
        if (c->next != NULL) {
            c->next->prev = c;
        }
    } else {
        c->next = h->freeList;
        h->freeList = c;
        c->prev = NULL;
        if (c->next != NULL) {
            c->next->prev = c;
        }
    }

    if (c != NULL && c->next == (Chunk *)((u8 *)c + c->size + sizeof(Chunk))) {
        Chunk *next = c->next;
        c->next = next->next;
        if (c->next != NULL) {
            c->next->prev = c;
        }
        c->size += next->size + sizeof(Chunk);
    }
    if (c->prev != NULL && c == (Chunk *)((u8 *)c->prev + c->prev->size + sizeof(Chunk))) {
        Chunk *prev = c->prev;
        prev->next = c->next;
        if (prev->next != NULL) {
            prev->next->prev = prev;
        }
        prev->size += c->size + sizeof(Chunk);
    }

    rv = 0;

finish:
    OSRestoreInterrupts(enabled);
    return rv;
}
