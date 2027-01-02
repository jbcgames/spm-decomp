#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 expr);
extern void evtSetValue(u8 *evt, s32 expr, s32 val);
extern s32 abs(s32 x);

s32 func_80206ef8(u8 *evt, s32 isFirstCall);

s32 func_80206ef8(u8 *evt, s32 isFirstCall)
{
    s32 var = (*(s32 **)(evt + 0x14))[0];
    s32 val = evtGetValue(evt, var);

    (void)isFirstCall;
    evtSetValue(evt, var, abs(val));
    return 2;
}

} // extern "C"
