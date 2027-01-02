#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 arg);

s32 func_802050a4(u8 *evt, s32 isFirstCall);

s32 func_802050a4(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *p = *(u8 **)(npc + 0x534);
    (void)isFirstCall;
    if (evtGetValue(evt, (*(s32 **)(evt + 0x14))[0]) == 0) {
        *(f32 *)(p + 0) = *(f32 *)(npc + 0x55c);
        *(f32 *)(p + 4) = *(f32 *)(npc + 0x560);
        *(f32 *)(p + 8) = *(f32 *)(npc + 0x564);
    } else {
        *(f32 *)(npc + 0x55c) = *(f32 *)(p + 0);
        *(f32 *)(npc + 0x560) = *(f32 *)(p + 4);
        *(f32 *)(npc + 0x564) = *(f32 *)(p + 8);
    }
    return 2;
}

} // extern "C"
