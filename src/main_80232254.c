#include <common.h>

extern "C" {

extern void effDelete(void *p);

void func_80232254(u8 *npc);

void func_80232254(u8 *npc)
{
    effDelete(*(void **)(npc + 0x518));
    *(void **)(npc + 0x518) = NULL;
    effDelete(*(void **)(npc + 0x51c));
    *(void **)(npc + 0x51c) = NULL;
}

} // extern "C"
