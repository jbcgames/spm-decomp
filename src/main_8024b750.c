#include <common.h>

extern "C" {

extern void func_802554f8(void *p, s32 a);

void func_8024b750(u8 *npc);

void func_8024b750(u8 *npc)
{
    if (*(void **)(npc + 0x510) != NULL) {
        func_802554f8(*(void **)(npc + 0x510), 1);
        *(void **)(npc + 0x510) = NULL;
    }
}

} // extern "C"
