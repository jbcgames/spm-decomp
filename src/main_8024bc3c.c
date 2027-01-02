#include <common.h>

extern "C" {

extern s32 func_8024bba0(void);
extern void evtSetValue(u8 *evt, s32 var, s32 val);

s32 func_8024bc3c(u8 *evt, s32 isFirstCall);

s32 func_8024bc3c(u8 *evt, s32 isFirstCall)
{
    s32 var = (*(s32 **)(evt + 0x14))[0];
    (void)isFirstCall;
    evtSetValue(evt, var, func_8024bba0());
    return 2;
}

} // extern "C"
