#include <common.h>

extern "C" {

extern u8 *lbl_805ae190;
extern s32 evtGetValue(u8 *evt, s32 arg);
extern void evtSetFloat(u8 *evt, s32 var, f32 val);

s32 func_801e6f4c(u8 *evt, s32 isFirstCall);

s32 func_801e6f4c(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    s32 id = evtGetValue(evt, args[0]);
    s32 vx = args[1];
    s32 vy = args[2];
    s32 vz = args[3];
    s32 n = *(s32 *)(lbl_805ae190 + 0);
    u8 *p = *(u8 **)(lbl_805ae190 + 4);
    s32 i;
    (void)isFirstCall;
    for (i = 0; i < n; i++, p += 0x220) {
        if ((*(u16 *)(p + 2) & 1U) && *(s8 *)(p + 0) == id) {
            goto found;
        }
    }
    p = NULL;
found:
    if (p != NULL) {
        evtSetFloat(evt, vx, *(f32 *)(p + 4));
        evtSetFloat(evt, vy, *(f32 *)(p + 8));
        evtSetFloat(evt, vz, *(f32 *)(p + 0xc));
    }
    return 2;
}

} // extern "C"
