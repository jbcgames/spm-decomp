#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 arg);
extern u8 *npcGetPartById(u8 *npc, s32 id);

s32 func_801f2d48(u8 *evt, s32 isFirstCall);

s32 func_801f2d48(u8 *evt, s32 isFirstCall)
{
    s32 mode = evtGetValue(evt, (*(s32 **)(evt + 0x14))[0]);
    u8 *part = npcGetPartById(*(u8 **)(evt + 0x168), 1);
    (void)isFirstCall;
    switch (mode) {
    case 2:
        *(f32 *)(part + 0x24) = 24.0f;
        *(f32 *)(part + 0x40) = 36.0f;
        break;
    case 1:
        *(f32 *)(part + 0x24) = 20.0f;
        *(f32 *)(part + 0x40) = 40.0f;
        break;
    default:
        *(f32 *)(part + 0x24) = 0.0f;
        *(f32 *)(part + 0x40) = 60.0f;
        break;
    }
    return 2;
}

} // extern "C"
