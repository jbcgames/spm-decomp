#include <common.h>

extern "C" {

extern u8 *npcIdToPtr(s32 id);

s32 func_80203a00(u8 *evt, s32 isFirstCall);

s32 func_80203a00(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    (void)isFirstCall;
    if (*(s32 *)(npc + 0x518) > 0) {
        u8 *o = npcIdToPtr(*(s32 *)(npc + 0x518));
        if (o != NULL) {
            (*(s32 *)(o + 0x51c))++;
        }
    }
    return 2;
}

} // extern "C"
