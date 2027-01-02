#include <common.h>

void func_801d8ff0(u8 *a0);
void func_801d9008(u8 *a0);
void func_801d900c(u8 *a0);
void func_801d9038(void);
s32 func_801d903c(u8 *a0);

extern void func_801cc644(u8 *a0);
extern void func_801cc8d0(u8 *a0);

void func_801d8ff0(u8 *a0) {
    *(f32 *)(a0 + 0x3b8) = 0.0f;
    *(f32 *)(a0 + 0x45c) = 0.3f;
    *(f32 *)(a0 + 0x44c) = 0.0f;
    func_801cc644(a0);
}

void func_801d9008(u8 *a0) {
    func_801cc8d0(a0);
}

void func_801d900c(u8 *a0) {
    *(s32 *)(a0 + 0x2f8) = 12;
    *(f32 *)(a0 + 0x3b8) *= -1.0f;
    *(f32 *)(a0 + 0x45c) = 4.5f;
    *(f32 *)(a0 + 0x44c) = 0.0f;
}

void func_801d9038(void) {
}

s32 func_801d903c(u8 *a0) {
    u8 *r4 = *(u8 **)(a0 + 0x168);
    *(f32 *)(r4 + 0x3b8) = (*(s32 *)(r4 + 0x49c) == 0x97) ? 100.0f : 200.0f;
    *(f32 *)(r4 + 0x45c) = 4.5f;
    *(f32 *)(r4 + 0x44c) = 0.0f;
    return 2;
}
