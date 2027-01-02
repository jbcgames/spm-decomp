#include <common.h>

void func_800a779c(u8 *a0);
void func_800a77a8(u8 *a0, s32 a1);
void func_800a77f0(u8 *a0, s32 a1, s32 a2);

extern void func_800631b8(void *a0);

void func_800a779c(u8 *a0) {
    func_800631b8(*(u8 **)(a0 + 0xc) + 0xd8);
}

void func_800a77a8(u8 *a0, s32 a1) {
    u8 *r8 = *(u8 **)(a0 + 0xc);
    s32 i;
    for (i = 0; i < *(s32 *)(r8 + 0x10); i++) {
        if (*(s32 *)(*(u8 **)(r8 + 0x14) + i * 0x2c) == a1) {
            *(u8 *)(r8 + i * 8 + 0x18) = 0;
        }
    }
}

void func_800a77f0(u8 *a0, s32 a1, s32 a2) {
    u8 *r8 = *(u8 **)(a0 + 0xc);
    s32 v = (a2 != 0);
    s32 i;
    for (i = 0; i < *(s32 *)(r8 + 0x10); i++) {
        if (*(s32 *)(*(u8 **)(r8 + 0x14) + i * 0x2c) == a1) {
            *(s32 *)(r8 + i * 8 + 0x1c) = v;
        }
    }
}
