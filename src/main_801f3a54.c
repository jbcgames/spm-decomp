#include <common.h>

extern "C" {

extern s32 marioKeyOffChk(void);
extern s32 marioCtrlOffChk(void);

s32 func_801f3a54(u8 *evt, s32 isFirstCall);

s32 func_801f3a54(u8 *evt, s32 isFirstCall)
{
    (void)evt;
    (void)isFirstCall;
    if (marioKeyOffChk() != 0 || marioCtrlOffChk() != 0) {
        return 0;
    }
    return 2;
}

} // extern "C"
