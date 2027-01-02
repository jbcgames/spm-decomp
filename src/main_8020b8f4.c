#include <common.h>

extern "C" {

extern u16 *lbl_805aea00;
extern void evtSetValue(u8 *evt, s32 var, s32 val);

s32 func_8020b8f4(u8 *evt, s32 isFirstCall);

s32 func_8020b8f4(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    (void)isFirstCall;
    evtSetValue(evt, args[1], (*lbl_805aea00 & args[0]) ? 1 : 0);
    return 2;
}

} // extern "C"
