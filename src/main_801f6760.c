#include <common.h>

extern "C" {

extern u8 *npcGetPartById(u8 *npc, s32 id);
extern f32 evtGetFloat(u8 *evt, s32 arg);
extern f32 intplGetValue(s32 mode, s32 cur, s32 max, f32 start, f32 end);

s32 func_801f6760(u8 *evt, s32 isFirstCall);

s32 func_801f6760(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 *args = *(s32 **)(evt + 0x14);
    f32 v;
    npcGetPartById(npc, 1);
    v = evtGetFloat(evt, args[0]);
    if (isFirstCall != 0) {
        *(f32 *)(npc + 0x45c) = v / 1000.0f;
        *(f32 *)(npc + 0x44c) = 0.0f;
    }
    *(u8 *)(npc + 0xff) = (u8)(s32)intplGetValue(0, (s32)(1000.0f * *(f32 *)(npc + 0x44c)), (s32)(1000.0f * *(f32 *)(npc + 0x45c)), 255.0f, 0.0f);
    return 0;
}

} // extern "C"
