#include <common.h>

extern "C" {

extern u8 *lbl_805ae9f8;
extern s32 evtGetValue(u8 *evt, s32 expr);

s32 func_801e92ac(u8 *evt, s32 isFirstCall);

s32 func_801e92ac(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    s32 val = evtGetValue(evt, args[0]);

    (void)isFirstCall;
    if (val <= 0)
    {
        return (*(s32 *)(lbl_805ae9f8 + 0x18) != 0) ? 2 : 0;
    }
    return (*(s32 *)(lbl_805ae9f8 + 0x10) >= val) ? 2 : 0;
}

} // extern "C"
