#include <common.h>

extern "C" {

extern void func_8009a6f0(void *p, s32 a);
extern void func_801aaca4(u8 *npc);

void func_801e5974(u8 *npc);

void func_801e5974(u8 *npc)
{
    if (*(void **)(npc + 0x52c) != NULL) {
        func_8009a6f0(*(void **)(npc + 0x52c), 0);
        *(void **)(npc + 0x52c) = NULL;
    }
    func_801aaca4(npc);
}

} // extern "C"
