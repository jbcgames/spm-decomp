#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 expr);
extern u8 *lbl_805aea10;

s32 func_8022bfe8(u8 *evt, s32 isFirstCall);

s32 func_8022bfe8(u8 *evt, s32 isFirstCall)
{
    s32 target = evtGetValue(evt, *(s32 *)(*(u8 **)(evt + 0x14)));
    u8 *p = lbl_805aea10 + 0x644;
    s32 i;

    (void)isFirstCall;
    for (i = 0; i < 18; i++, p += 0x30)
    {
        if (*(s32 *)(p + 0x24) == target)
        {
            *(u32 *)p |= 1U;
        }
    }
    return 2;
}

} // extern "C"
