#include <common.h>

extern void func_801cc644(u8 *p, s32 a1, s32 a2);
extern void func_801cc8d0(void);
extern void func_801ccf74(u8 *p, s32 a1, s32 a2);
extern void func_801cd124(void);

void func_8023452c(u8 *p, s32 a1, s32 a2);
void func_8023452c(u8 *p, s32 a1, s32 a2) {
    *(s32 *)(p + 0x52c) = 1;
    *(u32 *)(p + 0x398) |= 1U;
    func_801cc644(p, a1, a2);
}

void func_80234544(void);
void func_80234544(void) { func_801cc8d0(); }

void func_80234548(u8 *p, s32 a1, s32 a2);
void func_80234548(u8 *p, s32 a1, s32 a2) {
    *(s32 *)(p + 0x52c) = 1;
    *(u32 *)(p + 0x398) |= 1U;
    func_801ccf74(p, a1, a2);
}

void func_80234560(void);
void func_80234560(void) { func_801cd124(); }
