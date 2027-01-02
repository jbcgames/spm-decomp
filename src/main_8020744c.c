#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 expr);
extern void evtSetValue(u8 *evt, s32 expr, s32 val);
extern s32 abs(s32 x);

s32 func_8020744c(u8 *evt, s32 isFirstCall);

s32 func_8020744c(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    s32 a = evtGetValue(evt, args[0]);
    s32 b = evtGetValue(evt, args[1]);

    (void)isFirstCall;
    evtSetValue(evt, args[0], abs(a - b));
    return 2;
}

} // extern "C"
