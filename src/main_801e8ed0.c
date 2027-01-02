#include <common.h>

extern "C" {

extern u8 *lbl_805ae9f8;
extern s32 evtGetValue(u8 *evt, s32 var);

s32 func_801e8ed0(u8 *evt, s32 isFirstCall);

s32 func_801e8ed0(u8 *evt, s32 isFirstCall)
{
    s32 v = evtGetValue(evt, (*(s32 **)(evt + 0x14))[0]);
    (void)isFirstCall;
    if (*(s32 *)(lbl_805ae9f8 + 8) != v) {
        *(s32 *)(lbl_805ae9f8 + 8) = v;
        *(f32 *)(lbl_805ae9f8 + 0xc) = 0.0f;
        *(s32 *)(lbl_805ae9f8 + 0x18) = 0;
        *(s32 *)(lbl_805ae9f8 + 0x10) = 0;
    }
    return 2;
}

} // extern "C"
