#include <common.h>

extern "C" {

extern f32 evtGetFloat(u8 *evt, s32 var);
extern void evtSetFloat(u8 *evt, s32 var, f32 val);

s32 func_8022eea4(u8 *evt, s32 isFirstCall);

s32 func_8022eea4(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    f32 v = evtGetFloat(evt, args[0]);
    (void)isFirstCall;
    evtSetFloat(evt, args[1], 1.0f / v);
    return 2;
}

} // extern "C"
