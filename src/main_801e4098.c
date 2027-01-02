#include <common.h>

extern "C" {

extern s32 camCheck3d(s32 id);
extern void npcFinishFlipInstant(u8 *npc);

s32 func_801e4098(u8 *evt, s32 isFirstCall);

s32 func_801e4098(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 v = camCheck3d(5);
    (void)isFirstCall;
    if (*(s32 *)(npc + 0x2ec) != v) {
        *(s32 *)(npc + 0x2ec) = v;
        npcFinishFlipInstant(npc);
    }
    return 2;
}

} // extern "C"
