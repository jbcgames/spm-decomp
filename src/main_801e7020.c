#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 expr);
extern f32 evtGetFloat(u8 *evt, s32 expr);
extern void evtSetFloat(u8 *evt, s32 expr, f32 val);
extern u8 *lbl_805ae190;

s32 func_801e7020(u8 *evt);

s32 func_801e7020(u8 *evt) {
    s32 *args = *(s32 **)(evt + 0x14);
    s32 id = evtGetValue(evt, args[0]);
    f32 x = evtGetFloat(evt, args[1]);
    s32 a1 = args[1];
    f32 y = evtGetFloat(evt, args[2]);
    s32 a2 = args[2];
    f32 z = evtGetFloat(evt, args[3]);
    s32 a3 = args[3];
    s32 a4 = args[4];
    s32 n = *(s32 *)(lbl_805ae190 + 0);
    u8 *cur = *(u8 **)(lbl_805ae190 + 4);
    u8 *found = 0;
    s32 i;
    for (i = 0; i < n; i++, cur += 0x220) {
        if ((*(u16 *)(cur + 2) & 1) && (s32)*(s8 *)(cur + 0) == id) {
            found = cur;
            break;
        }
    }
    if (found != 0) {
        f32 scale = 0.01f * *(f32 *)(found + 0x14);
        y += 0.5f * (100.0f * scale);
        evtSetFloat(evt, a1, x);
        evtSetFloat(evt, a2, y);
        evtSetFloat(evt, a3, z);
        evtSetFloat(evt, a4, scale);
    }
    return 2;
}

} // extern "C"
