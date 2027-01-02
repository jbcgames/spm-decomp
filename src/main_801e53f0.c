#include <common.h>

extern "C" {

extern s32 marioKeyOffChk(void);
extern void evtSetValue(u8 *evt, s32 var, s32 val);

s32 func_801e53f0(u8 *evt, s32 isFirstCall);

s32 func_801e53f0(u8 *evt, s32 isFirstCall)
{
    s32 var = (*(s32 **)(evt + 0x14))[0];
    (void)isFirstCall;
    if (marioKeyOffChk() != 0) {
        evtSetValue(evt, var, 0);
    }
    return 2;
}

} // extern "C"
