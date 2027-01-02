#include <common.h>

extern void func_801ccf74(u8 *n, u16 *p, s32 a2);
extern void func_801cd124(void);

void func_80214bf0(void);
void func_80214bf4(u8 *n);

void func_80214ba4(u8 *n, u16 *p, s32 a2);
void func_80214ba4(u8 *n, u16 *p, s32 a2) {
    if (*p != 1) {
        *(void **)(n + 0x688) = (void *)func_80214bf4;
        *(f32 *)(n + 0x680) = 0.35f;
        return;
    }
    *(u32 *)(n + 8) &= ~0x08000004U;
    *(void **)(n + 0x688) = (void *)func_80214bf0;
    func_801ccf74(n, p, a2);
}

void func_80214bf0(void) { func_801cd124(); }

void func_80214bf4(u8 *n) {
    *(f32 *)(n + 0x680) -= *(f32 *)(n + 0x444);
    if (*(f32 *)(n + 0x680) <= 0.0f) {
        *(f32 *)(n + 0x680) = 0.0f;
    }
}
