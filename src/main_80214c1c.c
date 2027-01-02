#include <common.h>

extern "C" {

extern void evtSetValue(u8 *evt, s32 expr, s32 val);
extern s32 func_80176a10(void);
extern s32 func_8012b498(void);

s32 func_80214c1c(u8 *evt, s32 isFirstCall);

s32 func_80214c1c(u8 *evt, s32 isFirstCall)
{
    s32 outVar = *(s32 *)(*(u8 **)(evt + 0x14));
    u8 *npc = *(u8 **)(evt + 0x168);

    (void)isFirstCall;
    evtSetValue(evt, outVar, 1);
    if (func_80176a10() != 0)
    {
        evtSetValue(evt, outVar, 0);
        return 2;
    }
    if ((*(u32 *)(npc + 0xc) & 0x2000U) == 0 && func_8012b498() != 0)
    {
        evtSetValue(evt, outVar, 0);
        return 2;
    }
    return 2;
}

} // extern "C"
