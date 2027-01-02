#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern s32 marioKeyOffChk(void);
extern s32 marioCtrlOffChk(void);
extern s32 func_80146f0c(void);
extern s32 func_8014680c(void);

s32 func_801e2ac8(u8 *evt, s32 isFirstCall);

s32 func_801e2ac8(u8 *evt, s32 isFirstCall)
{
    u8 *m = marioGetPtr();
    (void)evt;
    (void)isFirstCall;
    if (*(s32 *)(m + 0x1c4) != 0 && *(u16 *)(m + 0x2c) == 4U && 0.0f == *(f32 *)(m + 0x50)) {
        return 2;
    }
    if (marioKeyOffChk() != 0 || marioCtrlOffChk() != 0) {
        return 0;
    }
    if (func_80146f0c() == 0) {
        return 0;
    }
    return (func_8014680c() != 0) ? 2 : 0;
}

} // extern "C"
