#include <common.h>

void func_80253a0c(u8 *a0, s32 a1);
void func_80253a88(u8 *a0);
void func_80253a98(u8 *a0);

extern void effDelete(u8 *a0);
extern void func_80253b18(void);
extern void dispEntry(s32 a0, s32 a1, void (*a2)(void), void *a3, f32 a4);

void func_80253a0c(u8 *a0, s32 a1) {
    u8 *r10 = *(u8 **)(a0 + 0xc);
    *(s32 *)(r10 + 0x80) = a1 % 10;
    a1 /= 10;
    *(s32 *)(r10 + 0x7c) = a1 % 10;
    a1 /= 10;
    *(s32 *)(r10 + 0x78) = a1 % 10;
}

void func_80253a88(u8 *a0) {
    u8 *r3 = *(u8 **)(a0 + 0xc);
    *(s32 *)(r3 + 0x84) = 1;
}

void func_80253a98(u8 *a0) {
    u16 fl = *(u16 *)(a0 + 0);
    u8 *r5 = *(u8 **)(a0 + 0xc);
    if ((fl & 4U) != 0) {
        *(u16 *)(a0 + 0) = (u16)(fl & ~4U);
        effDelete(a0);
        return;
    }
    *(s32 *)(r5 + 0x1c) += 1;
    *(s32 *)(r5 + 0x40) += 1;
    *(s32 *)(r5 + 0x50) += 1;
    if (*(s32 *)(r5 + 0x84) == 1) {
        *(s32 *)(r5 + 0x14) += 1;
        *(s32 *)(r5 + 0x58) += 1;
    }
    dispEntry(0xb, 4, func_80253b18, a0, 800.0f);
}
