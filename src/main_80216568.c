#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 arg);
extern u8 *npcGetPartById(u8 *npc, s32 id);

s32 func_80216568(u8 *evt, s32 isFirstCall);

s32 func_80216568(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *part = npcGetPartById(npc, evtGetValue(evt, (*(s32 **)(evt + 0x14))[0]));
    f32 step;
    (void)isFirstCall;
    step = (180.0f / *(f32 *)(npc + 0x614)) * *(f32 *)(npc + 0x444);
    *(f32 *)(part + 0xc8) += step;
    if (*(f32 *)(part + 0xc8) > 360.0f) {
        *(f32 *)(part + 0xc8) = 0.0f;
        return 2;
    }
    return 0;
}

} // extern "C"
