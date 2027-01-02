#include <common.h>

extern "C" {

extern u16 *lbl_805aea00;
extern s32 evtGetValue(u8 *evt, s32 expr);

s32 func_8020a1d8(u8 *evt, s32 isFirstCall);

s32 func_8020a1d8(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    s32 flag = evtGetValue(evt, args[0]);
    s32 mask = evtGetValue(evt, args[1]);

    (void)isFirstCall;
    if (flag != 0)
    {
        *lbl_805aea00 |= mask;
    }
    else
    {
        *lbl_805aea00 &= ~mask;
    }
    return 2;
}

} // extern "C"
