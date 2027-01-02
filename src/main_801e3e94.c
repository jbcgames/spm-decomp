#include <common.h>

extern "C" {

extern f32 evtGetFloat(u8 *evt, s32 arg);
extern void func_800bdc68(s32 a, f32 x, f32 y, f32 z);

s32 func_801e3e94(u8 *evt, s32 isFirstCall);

s32 func_801e3e94(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    f32 x = evtGetFloat(evt, args[0]);
    f32 y = evtGetFloat(evt, args[1]);
    f32 z = evtGetFloat(evt, args[2]);
    (void)isFirstCall;
    func_800bdc68(0, x, 15.0f + y, z);
    return 2;
}

} // extern "C"
