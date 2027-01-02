#include <common.h>

extern "C" {

extern void *marioGetPtr(void);
extern void evtSetValue(u8 *evt, s32 expr, s32 val);
extern s32 marioCheck3d(void);
extern s32 func_8014abf8(void);

s32 func_80213334(u8 *evt, s32 isFirstCall);

s32 func_80213334(u8 *evt, s32 isFirstCall)
{
    s32 outVar = *(s32 *)(*(u8 **)(evt + 0x14));
    u8 *npc;

    (void)isFirstCall;
    marioGetPtr();
    npc = *(u8 **)(evt + 0x168);
    evtSetValue(evt, outVar, 0);

    if (*(s32 *)(npc + 0x2ec) == 0 && marioCheck3d() != 0)
    {
        return 2;
    }
    if (*(s32 *)(npc + 0x2ec) == 1 && marioCheck3d() == 0)
    {
        return 2;
    }
    if (func_8014abf8() == 0)
    {
        return 2;
    }
    evtSetValue(evt, outVar, 1);
    return 2;
}

} // extern "C"
