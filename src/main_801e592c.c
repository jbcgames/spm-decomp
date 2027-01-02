#include <common.h>

extern "C" {

extern void func_8009a6f0(void *p, s32 a);

void func_801e592c(u8 *npc);

void func_801e592c(u8 *npc)
{
    if (*(void **)(npc + 0x52c) != NULL) {
        func_8009a6f0(*(void **)(npc + 0x52c), 1);
        *(void **)(npc + 0x52c) = NULL;
    }
}

} // extern "C"
