#include <common.h>

extern "C" {

extern void func_8014b518(s32 a, f32 b);

s32 func_801f4514(u8 *evt, s32 isFirstCall);

s32 func_801f4514(u8 *evt, s32 isFirstCall)
{
    (void)evt;
    (void)isFirstCall;
    func_8014b518(0, 0.0f);
    return 2;
}

} // extern "C"
