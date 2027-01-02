#include <common.h>

extern "C" {

extern void func_800b3a6c(void *p, s32 a);

void func_8023012c(u8 *npc);

void func_8023012c(u8 *npc)
{
    if (*(void **)(npc + 0x514) != NULL) {
        func_800b3a6c(*(void **)(npc + 0x514), 0);
        *(void **)(npc + 0x514) = NULL;
    }
}

} // extern "C"
