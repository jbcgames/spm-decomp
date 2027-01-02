#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 var);
extern u8 *npcGetPartById(u8 *npc, s32 id);
extern void evtSetFloat(u8 *evt, s32 var, f32 val);

s32 func_802245b0(u8 *evt, s32 isFirstCall);

s32 func_802245b0(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *part = npcGetPartById(*(u8 **)(evt + 0x168), evtGetValue(evt, args[0]));
    (void)isFirstCall;
    evtSetFloat(evt, args[1], *(f32 *)(part + 0x40));
    return 2;
}

} // extern "C"
