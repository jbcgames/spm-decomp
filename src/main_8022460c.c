#include <common.h>

extern "C" {

extern void evtSetValue(u8 *evt, s32 var, s32 val);

s32 func_8022460c(u8 *evt, s32 isFirstCall);

s32 func_8022460c(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    (void)isFirstCall;
    evtSetValue(evt, args[0], *(s32 *)(evt + 0x158));
    return 2;
}

} // extern "C"
