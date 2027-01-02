#include <common.h>

void func_8020fd78(u8 *a0);
void func_8020fd90(u8 *a0);
void func_8020fd94(u8 *a0);
void func_8020fdc0(void);
s32 func_8020fdc4(u8 *a0);

extern void func_801cc644(u8 *a0);
extern void func_801cc8d0(u8 *a0);

void func_8020fd78(u8 *a0) {
    *(f32 *)(a0 + 0x3b8) = 0.0f;
    *(f32 *)(a0 + 0x45c) = 0.3f;
    *(f32 *)(a0 + 0x44c) = 0.0f;
    func_801cc644(a0);
}

void func_8020fd90(u8 *a0) {
    func_801cc8d0(a0);
}

void func_8020fd94(u8 *a0) {
    *(s32 *)(a0 + 0x2f8) = 12;
    *(f32 *)(a0 + 0x3b8) *= -1.0f;
    *(f32 *)(a0 + 0x45c) = 3.0f;
    *(f32 *)(a0 + 0x44c) = 0.0f;
}

void func_8020fdc0(void) {
}

s32 func_8020fdc4(u8 *a0) {
    u8 *r4 = *(u8 **)(a0 + 0x168);
    if (*(s32 *)(r4 + 0x40c) != 0 || *(s32 *)(r4 + 0x408) != 0 || *(s32 *)(r4 + 0x410) != 0) {
        return 2;
    }
    if (*(f32 *)(r4 + 0x44c) >= *(f32 *)(r4 + 0x45c)) {
        return 2;
    }
    *(f32 *)(r4 + 0x3f0) = *(f32 *)(r4 + 0x518) * (*(f32 *)(r4 + 0x514) * *(f32 *)(r4 + 0x444));
    *(f32 *)(r4 + 0x3f4) = *(f32 *)(r4 + 0x51c) * (*(f32 *)(r4 + 0x514) * *(f32 *)(r4 + 0x444));
    *(f32 *)(r4 + 0x3f8) = *(f32 *)(r4 + 0x520) * (*(f32 *)(r4 + 0x514) * *(f32 *)(r4 + 0x444));
    return 0;
}
