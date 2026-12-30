#include <common.h>

static void *__OSArenaHi;
static void *s_mem2ArenaHi;
static void *__OSArenaLo = (void *)-1;
static void *s_mem2ArenaLo = (void *)-1;

void *OSGetMEM1ArenaHi(void);
void *OSGetMEM2ArenaHi(void);
void *OSGetArenaHi(void);
void *OSGetMEM1ArenaLo(void);
void *OSGetMEM2ArenaLo(void);
void *OSGetArenaLo(void);
void OSSetMEM1ArenaHi(void *addr);
void OSSetMEM2ArenaHi(void *addr);
void OSSetArenaHi(void *addr);
void OSSetMEM1ArenaLo(void *addr);
void OSSetMEM2ArenaLo(void *addr);
void OSSetArenaLo(void *addr);
void *OSAllocFromMEM1ArenaLo(u32 size, u32 align);

void *OSGetMEM1ArenaHi(void) {
    return __OSArenaHi;
}

void *OSGetMEM2ArenaHi(void) {
    return s_mem2ArenaHi;
}

void *OSGetArenaHi(void) {
    return __OSArenaHi;
}

void *OSGetMEM1ArenaLo(void) {
    return __OSArenaLo;
}

void *OSGetMEM2ArenaLo(void) {
    return s_mem2ArenaLo;
}

void *OSGetArenaLo(void) {
    return __OSArenaLo;
}

void OSSetMEM1ArenaHi(void *addr) {
    __OSArenaHi = addr;
}

void OSSetMEM2ArenaHi(void *addr) {
    s_mem2ArenaHi = addr;
}

void OSSetArenaHi(void *addr) {
    __OSArenaHi = addr;
}

void OSSetMEM1ArenaLo(void *addr) {
    __OSArenaLo = addr;
}

void OSSetMEM2ArenaLo(void *addr) {
    s_mem2ArenaLo = addr;
}

void OSSetArenaLo(void *addr) {
    __OSArenaLo = addr;
}

#define OSRoundUpPtr(x, align) ((void *)(((u32)(x) + (align) - 1) & ~((align) - 1)))

void *OSAllocFromMEM1ArenaLo(u32 size, u32 align) {
    void *ptr;
    u8 *arenaLo;

    ptr = OSGetMEM1ArenaLo();
    arenaLo = ptr = OSRoundUpPtr(ptr, align);
    arenaLo += size;
    arenaLo = OSRoundUpPtr(arenaLo, align);
    OSSetMEM1ArenaLo(arenaLo);
    return ptr;
}
