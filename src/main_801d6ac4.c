#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern s32 marioCtrlOnChk(void);
extern s32 marioChkKey(void);
extern void evtSetValue(u8 *evt, s32 expr, s32 val);

s32 func_801d6ac4(u8 *evt, s32 isFirstCall);

s32 func_801d6ac4(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *mp = marioGetPtr();

    (void)isFirstCall;
    if (*(s32 *)(mp + 0x1c4) != 0 &&
        marioCtrlOnChk() != 0 &&
        marioChkKey() != 0 &&
        *(u16 *)(mp + 0x2c) != 0x49)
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
