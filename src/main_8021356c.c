#include <common.h>

extern "C" {

extern u8 *lbl_805aea08;
extern s32 evtGetValue(u8 *evt, s32 expr);
extern u8 *evtNpcNameToPtr(u8 *evt, s32 name);

s32 func_8021356c(u8 *evt, s32 isFirstCall);

s32 func_8021356c(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    s32 name = evtGetValue(evt, args[0]);
    s32 val = evtGetValue(evt, args[1]);
    u8 *npc = evtNpcNameToPtr(evt, name);
    s32 idx = *(s32 *)(npc + 0x510);

    (void)isFirstCall;
    if (idx < 0)
    {
        return 2;
    }
    *(s32 *)(lbl_805aea08 + idx * 0x24 + 4) = 0;
    *(s32 *)(npc + 0x510) = -1;
    *(s32 *)(npc + 0x518) = val;
    return 2;
}

} // extern "C"
