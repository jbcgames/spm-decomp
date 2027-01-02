#include <common.h>

extern "C" {

extern s32 marioCheck3d(void);

s32 func_80207514(u8 *evt, s32 isFirstCall);

s32 func_80207514(u8 *evt, s32 isFirstCall)
{
    (void)isFirstCall;
    *(s32 *)(evt + 0x9c) = marioCheck3d();
    return 2;
}

} // extern "C"
