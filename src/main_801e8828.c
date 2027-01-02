#include <common.h>

extern "C" {

extern void effDelete(void *p);

void func_801e8828(u8 *npc);

void func_801e8828(u8 *npc)
{
    if (*(void **)(npc + 0x51c) != NULL) {
        effDelete(*(void **)(npc + 0x51c));
        *(void **)(npc + 0x51c) = NULL;
    }
}

} // extern "C"
