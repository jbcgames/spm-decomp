#include <common.h>

extern u8 lbl_8047a978[];
extern void func_801c2558(u8 *p, s32 a1);

void func_801fae7c(u8 *p, s32 a1);
void func_801fae7c(u8 *p, s32 a1) {
    u8 *n = *(u8 **)(p + 0x388);
    if (*(u8 **)(n + 0x8c) == lbl_8047a978) {
        *(u32 *)(p + 0x2c) &= ~0x6U;
        *(u32 *)(p + 0x30) &= ~0x80000800U;
        *(u32 *)(p + 0x2c) &= ~0x10000000U;
    } else {
        *(u32 *)(p + 0x30) |= 0x80000800U;
        *(u32 *)(p + 0x2c) |= 0x10000006U;
    }
    func_801c2558(p, a1);
}
