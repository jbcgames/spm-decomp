#include <common.h>

extern void func_801cc644(u8 *p, s32 a1, s32 a2);

void func_80207424(u8 *p, s32 a1, s32 a2);
void func_80207424(u8 *p, s32 a1, s32 a2) {
    *(u32 *)(p + 0x398) |= 0x100U;
    *(u32 *)(p + 8) &= ~0x800U;
    *(u32 *)(p + 0x46c) |= 0x100U;
    func_801cc644(p, a1, a2);
}
