#include <common.h>

extern "C" {

extern void func_800aa138(void *p, s32 a);

void func_8020169c(u8 *npc);

void func_8020169c(u8 *npc)
{
    if (*(void **)(npc + 0x51c) != NULL) {
        func_800aa138(*(void **)(npc + 0x51c), 0);
        *(void **)(npc + 0x51c) = NULL;
    }
}

} // extern "C"
