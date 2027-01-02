#include <common.h>

extern "C" {

extern u8 *lbl_805ae9f0;
extern s32 evtGetValue(u8 *evt, s32 arg);
extern void evtSetFloat(u8 *evt, s32 var, f32 val);

s32 func_801e1bb0(u8 *evt, s32 isFirstCall);

s32 func_801e1bb0(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    s32 idx = evtGetValue(evt, args[0]);
    (void)isFirstCall;
    evtSetFloat(evt, args[1], *(f32 *)(*(u8 **)(lbl_805ae9f0 + 8) + idx * 0x130 + 0x18));
    evtSetFloat(evt, args[2], *(f32 *)(*(u8 **)(lbl_805ae9f0 + 8) + idx * 0x130 + 0x1c));
    evtSetFloat(evt, args[3], *(f32 *)(*(u8 **)(lbl_805ae9f0 + 8) + idx * 0x130 + 0x20));
    return 2;
}

} // extern "C"
