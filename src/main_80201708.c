#include <common.h>

extern "C" {

extern f32 evtGetFloat(u8 *evt, s32 var);
extern void evtSetValue(u8 *evt, s32 var, s32 val);

s32 func_80201708(u8 *evt, s32 isFirstCall);

s32 func_80201708(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    (void)isFirstCall;
    evtGetFloat(evt, args[0]);
    evtSetValue(evt, args[1], 1);
    return 2;
}

} // extern "C"
