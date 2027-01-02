#include <common.h>

extern "C" {

extern f32 evtGetFloat(u8 *evt, s32 arg);
extern s32 rand(void);
extern void evtSetValue(u8 *evt, s32 var, s32 val);

s32 func_801e2cbc(u8 *evt, s32 isFirstCall);

s32 func_801e2cbc(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    s32 var = args[0];
    f32 v = evtGetFloat(evt, args[1]);
    (void)isFirstCall;
    evtSetValue(evt, var, (s32)((1.0f + v) * ((f32)rand() / 32768.0f)));
    return 2;
}

} // extern "C"
