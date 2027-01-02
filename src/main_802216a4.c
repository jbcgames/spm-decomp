#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern s32 marioCheck3d(void);
extern void evtSetValue(u8 *evt, s32 expr, s32 val);

s32 func_802216a4(u8 *evt, s32 isFirstCall);

s32 func_802216a4(u8 *evt, s32 isFirstCall)
{
    s32 var = (*(s32 **)(evt + 0x14))[0];

    (void)isFirstCall;
    marioGetPtr();
    if (!marioCheck3d())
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
