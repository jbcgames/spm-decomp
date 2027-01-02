#include <common.h>

u8 *effSpmConfetti(s32 a0, f64 x, f64 y, f64 z, s32 a4);

extern u8 *effEntry(void);
extern u8 *__memAlloc(s32 heap, s32 size);
extern void *func_8005fc64(void *a0, void *a1);
extern void func_800b43f0(void);
extern u8 lbl_8032a7f8[];

u8 *effSpmConfetti(s32 a0, f64 x, f64 y, f64 z, s32 a4) {
    u8 *eff = effEntry();
    u8 *work;
    f32 pos[3];
    s32 i;
    *(void **)(eff + 0x14) = lbl_8032a7f8;
    work = __memAlloc(4, (a0 == 0) ? 0x2428 : 0x268);
    *(u8 **)(eff + 0xc) = work;
    *(void (**)(void))(eff + 0x10) = func_800b43f0;
    *(u16 *)(eff + 0) |= 2U;
    *(s32 *)(work + 0) = a0;
    *(u8 *)(work + 0xc) = 0;
    *(f32 *)(work + 0x10) = (f32)x;
    *(f32 *)(work + 0x14) = (f32)y;
    *(f32 *)(work + 0x18) = (f32)z;
    *(s32 *)(work + 8) = a4;
    *(s32 *)(work + 4) = 0;
    pos[0] = (f32)x;
    pos[1] = (f32)y;
    pos[2] = (f32)z;
    (void)pos;
    *(void **)(work + 0x20) = func_8005fc64(lbl_8032a7f8 + 0xc, lbl_8032a7f8 + 0x16);
    *(s16 *)(work + 0x26) = (s16)((a0 == 0) ? 0x100 : 0x10);
    for (i = 0; i < *(s16 *)(work + 0x26); i++) {
        *(u8 *)(work + i * 0x24 + 0x28) = 0;
    }
    *(s32 *)(work + 0x1c) = 0;
    if (*(s32 *)(work + 0) == 0) {
        *(s16 *)(work + 0x24) = 0xf0;
    } else {
        *(s16 *)(work + 0x24) = 0x78;
    }
    return eff;
}
