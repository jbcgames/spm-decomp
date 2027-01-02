#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 arg);
extern u8 *npcGetPartById(u8 *npc, s32 id);
extern void evtSetFloat(u8 *evt, s32 var, f32 val);

s32 func_80230254(u8 *evt, s32 isFirstCall);

s32 func_80230254(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    s32 val = evtGetValue(evt, args[0]);
    s32 var = args[1];
    u8 *part = npcGetPartById(*(u8 **)(evt + 0x168), 1);
    (void)isFirstCall;
    evtSetFloat(evt, var, (f32)val * (1.0f - 0.7f * (1.0f - *(f32 *)(part + 0xf4))));
    return 2;
}

} // extern "C"
