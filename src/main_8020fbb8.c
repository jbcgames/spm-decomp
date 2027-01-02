#include <common.h>

extern "C" {

extern void evtSetValue(u8 *evt, s32 expr, s32 val);
extern s32 func_8014abf8(void);

s32 func_8020fbb8(u8 *evt, s32 isFirstCall);

s32 func_8020fbb8(u8 *evt, s32 isFirstCall)
{
    s32 var = (*(s32 **)(evt + 0x14))[0];

    (void)isFirstCall;
    evtSetValue(evt, var, 0);
    if (func_8014abf8())
    {
        evtSetValue(evt, var, 1);
    }
    return 2;
}

} // extern "C"
