#include <common.h>

extern void func_801cc644(u8 *p, s32 a1, s32 a2);
extern void func_801ccf74(u8 *p, s32 a1, s32 a2);
extern void func_801cd404(u8 *p, s32 a1, s32 a2);

void func_801e87e0(u8 *p, s32 a1, s32 a2);
void func_801e87e0(u8 *p, s32 a1, s32 a2) {
    *(u32 *)(p + 8) &= ~0x08000000U;
    *(s32 *)(p + 0x53c) = 0;
    func_801cc644(p, a1, a2);
}

void func_801e87f8(u8 *p, s32 a1, s32 a2);
void func_801e87f8(u8 *p, s32 a1, s32 a2) {
    *(u32 *)(p + 8) &= ~0x08000000U;
    *(s32 *)(p + 0x53c) = 0;
    func_801ccf74(p, a1, a2);
}

void func_801e8810(u8 *p, s32 a1, s32 a2);
void func_801e8810(u8 *p, s32 a1, s32 a2) {
    *(u32 *)(p + 8) &= ~0x08000000U;
    *(s32 *)(p + 0x53c) = 0;
    func_801cd404(p, a1, a2);
}
