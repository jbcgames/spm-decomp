#include <common.h>

extern "C" {

extern void effSoftDelete(void *p);

s32 func_801e41f0(u8 *evt, s32 isFirstCall);

s32 func_801e41f0(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    (void)isFirstCall;
    *(f32 *)(npc + 0x3b8) = 0.0f;
    if (*(void **)(npc + 0x318) != NULL) {
        effSoftDelete(*(void **)(npc + 0x318));
        *(void **)(npc + 0x318) = NULL;
    }
    return 2;
}

} // extern "C"
