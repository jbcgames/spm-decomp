#include <common.h>

extern "C" {

extern s32 marioKeyOffChk(void);
extern s32 marioCtrlOffChk(void);
extern void evtSetValue(u8 *evt, s32 expr, s32 val);

s32 func_802150b4(u8 *evt, s32 isFirstCall);

s32 func_802150b4(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);

    (void)isFirstCall;
    if (marioKeyOffChk() || marioCtrlOffChk())
    {
        evtSetValue(evt, args[0], 1);
    }
    else
    {
        evtSetValue(evt, args[0], 0);
    }
    return 2;
}

} // extern "C"
