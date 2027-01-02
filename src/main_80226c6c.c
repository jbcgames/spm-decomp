#include <common.h>

s32 func_80226c6c(u8 *a0);
void func_80226c84(u8 *a0);
void func_80226ccc(u8 *a0);
void func_80226d14(u8 *a0);
void func_80226d70(void);

extern void func_801cc644(u8 *a0);
extern void func_801cc8d0(u8 *a0);

s32 func_80226c6c(u8 *a0) {
    u8 *r4 = *(u8 **)(a0 + 0x168);
    *(u32 *)(r4 + 0x3e4) |= 1U;
    return 2;
}

void func_80226c84(u8 *a0) {
    s32 v = *(s32 *)(a0 + 0x514);
    s32 ok;
    if (v >= 1 && v < 10) {
        ok = 1;
    } else if (v >= 10 && v < 100) {
        ok = 1;
    } else {
        ok = 0;
    }
    if (ok == 0) {
        func_801cc644(a0);
    }
}

void func_80226ccc(u8 *a0) {
    s32 v = *(s32 *)(a0 + 0x514);
    s32 ok;
    if (v >= 1 && v < 10) {
        ok = 1;
    } else if (v >= 10 && v < 100) {
        ok = 1;
    } else {
        ok = 0;
    }
    if (ok == 0) {
        func_801cc8d0(a0);
    }
}

void func_80226d14(u8 *a0) {
    s32 v = *(s32 *)(a0 + 0x514);
    s32 ok;
    if (v >= 1 && v < 10) {
        ok = 1;
    } else if (v >= 10 && v < 100) {
        ok = 1;
    } else {
        ok = 0;
    }
    if (ok == 0) {
        *(s32 *)(a0 + 0x2f8) = 12;
        *(f32 *)(a0 + 0x3b8) *= -1.0f;
    }
}

void func_80226d70(void) {
}
