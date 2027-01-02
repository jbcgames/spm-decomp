#include <common.h>

extern "C" {

extern void effSoftDelete(void *p);

s32 func_802057ec(u8 *evt, s32 isFirstCall);

s32 func_802057ec(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    (void)isFirstCall;
    *(s32 *)(npc + 0x314) = 0;
    if (*(void **)(npc + 0x318) != NULL) {
        effSoftDelete(*(void **)(npc + 0x318));
        *(void **)(npc + 0x318) = NULL;
    }
    return 2;
}

} // extern "C"
