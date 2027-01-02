#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern void evtSetValue(u8 *evt, s32 expr, s32 val);
extern s32 func_80176a10(void);
extern s32 func_8012b090(void);

s32 func_801e69ac(u8 *evt, s32 isFirstCall);

s32 func_801e69ac(u8 *evt, s32 isFirstCall)
{
    s32 outVar = *(s32 *)(*(u8 **)(evt + 0x14));
    u8 *mario = marioGetPtr();

    (void)isFirstCall;
    evtSetValue(evt, outVar, 1);
    if (func_80176a10() != 0)
    {
        evtSetValue(evt, outVar, 0);
        return 2;
    }
    if (func_8012b090() == 0)
    {
        evtSetValue(evt, outVar, 0);
        return 2;
    }
    if (*(u16 *)(mario + 0x2c) == 0x47 || *(u16 *)(mario + 0x2c) == 0x48)
    {
        evtSetValue(evt, outVar, 0);
        return 2;
    }
    return 2;
}

} // extern "C"
