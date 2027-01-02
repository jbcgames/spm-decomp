#include <common.h>

extern "C" {

extern s32 func_8012cea8(void);
extern void evtSetValue(u8 *evt, s32 expr, s32 val);

s32 func_801e7c6c(u8 *evt, s32 isFirstCall);

s32 func_801e7c6c(u8 *evt, s32 isFirstCall)
{
    s32 var = (*(s32 **)(evt + 0x14))[0];

    (void)isFirstCall;
    if (func_8012cea8())
    {
        evtSetValue(evt, var, 1);
    }
    else
    {
        evtSetValue(evt, var, 0);
    }
    return 2;
}

} // extern "C"
