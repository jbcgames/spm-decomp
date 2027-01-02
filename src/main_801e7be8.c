#include <common.h>

extern "C" {

extern u8 *npcGetPartById(u8 *npc, s32 id);
extern void evtSetValue(u8 *evt, s32 expr, s32 val);

s32 func_801e7be8(u8 *evt, s32 isFirstCall);

s32 func_801e7be8(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    s32 var = args[0];
    s32 count = 0;
    u8 *part = npcGetPartById(*(u8 **)(evt + 0x168), 1);

    (void)isFirstCall;
    if (*(s32 *)(part + 0x2d8) == -1)
    {
        count++;
    }
    if (*(s32 *)(part + 0x2dc) == -1)
    {
        count++;
    }
    evtSetValue(evt, var, count);
    return 2;
}

} // extern "C"
