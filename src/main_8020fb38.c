#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 expr);
extern void evtSetValue(u8 *evt, s32 expr, s32 val);
extern u8 *npcGetPartById(u8 *npc, s32 id);

s32 func_8020fb38(u8 *evt, s32 isFirstCall);

s32 func_8020fb38(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    s32 id = evtGetValue(evt, args[0]);
    s32 var = args[1];
    u8 *part = npcGetPartById(*(u8 **)(evt + 0x168), id);

    (void)isFirstCall;
    if (*(u32 *)(part + 0x2c) & 1U)
    {
        evtSetValue(evt, var, 0);
    }
    else
    {
        evtSetValue(evt, var, 1);
    }
    return 2;
}

} // extern "C"
