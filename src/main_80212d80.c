#include <common.h>

extern "C" {

extern void *__memAlloc(s32 heap, u32 size);
extern void *memset(void *dst, s32 val, u32 size);
extern f32 reviseAngle(f32 angle);
extern u8 *lbl_805aea08;

s32 func_80212d80(u8 *evt);

s32 func_80212d80(u8 *evt) {
    s32 i;
    lbl_805aea08 = (u8 *)__memAlloc(1, 0x128);
    memset(lbl_805aea08, 0, 0x128);
    *(u8 **)(lbl_805aea08 + 0x124) = *(u8 **)(evt + 0x168);
    *(s32 *)(lbl_805aea08 + 0) = 0;
    for (i = 0; i < 8; i++) {
        u8 *p = lbl_805aea08 + i * 0x24;
        *(f32 *)(p + 0x1c) = 1.0f;
        *(f32 *)(p + 0x18) = reviseAngle(-(45.0f * (f32)i));
        *(f32 *)(p + 0x20) = 8.5f;
    }
    return 2;
}

} // extern "C"
