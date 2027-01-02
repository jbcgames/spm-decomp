#include <common.h>

extern "C" {

extern u8 *lbl_805aea08;
extern f32 evtGetFloat(u8 *evt, s32 arg);

s32 func_802132c8(u8 *evt, s32 isFirstCall);

s32 func_802132c8(u8 *evt, s32 isFirstCall)
{
    f32 v = evtGetFloat(evt, (*(s32 **)(evt + 0x14))[0]);
    (void)isFirstCall;
    *(f32 *)(lbl_805aea08 + 0x1c) = v;
    *(f32 *)(lbl_805aea08 + 0x40) = v;
    *(f32 *)(lbl_805aea08 + 0x64) = v;
    *(f32 *)(lbl_805aea08 + 0x88) = v;
    *(f32 *)(lbl_805aea08 + 0xac) = v;
    *(f32 *)(lbl_805aea08 + 0xd0) = v;
    *(f32 *)(lbl_805aea08 + 0xf4) = v;
    *(f32 *)(lbl_805aea08 + 0x118) = v;
    return 2;
}

} // extern "C"
