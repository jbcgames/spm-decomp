#include <common.h>

extern "C" {

extern s32 func_80176a10(void);
extern void evtSetValue(u8 *evt, s32 expr, s32 val);

s32 func_8020a8e0(u8 *evt, s32 isFirstCall);

s32 func_8020a8e0(u8 *evt, s32 isFirstCall)
{
    s32 var = (*(s32 **)(evt + 0x14))[0];

    (void)isFirstCall;
    if (func_80176a10())
    {
        evtSetValue(evt, var, 1);
        return 2;
    }
    evtSetValue(evt, var, 0);
    return 2;
}

} // extern "C"
