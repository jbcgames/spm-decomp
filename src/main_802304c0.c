#include <common.h>

void func_802304c0(u8 *a0, s32 a1);
s32 func_80230648(u8 *a0);

extern u8 lbl_804d87c8[];
extern void func_801c2558(u8 *a0, s32 a1);

void func_802304c0(u8 *a0, s32 a1) {
    u8 *base = lbl_804d87c8;
    u8 *r6 = *(u8 **)(a0 + 0x388);
    void *p;
    if (*(s32 *)(r6 + 0x52c) != 0) {
        *(f32 *)(a0 + 0x40) = 18.0f;
        *(f32 *)(a0 + 0x3c) = 20.0f;
        switch (*(s32 *)(r6 + 0x49c)) {
            case 0x64: p = base + 0x364; break;
            case 0x65: p = base + 0x3f4; break;
            case 0x63: p = base + 0x2d4; break;
            default: p = NULL; break;
        }
        *(void **)(a0 + 0x4c) = p;
        if (*(s32 *)(r6 + 0x514) != 0) {
            *(u32 *)(a0 + 0x30) &= ~4U;
        }
    } else if (*(s32 *)(r6 + 0x510) == 1) {
        *(f32 *)(a0 + 0x40) = 16.0f;
        *(f32 *)(a0 + 0x3c) = 26.0f;
        switch (*(s32 *)(r6 + 0x49c)) {
            case 0x64: p = base + 0x350; break;
            case 0x65: p = base + 0x3e0; break;
            case 0x63: p = base + 0x2c0; break;
            default: p = NULL; break;
        }
        *(void **)(a0 + 0x4c) = p;
        if (*(s32 *)(r6 + 0x514) != 0) {
            *(u32 *)(a0 + 0x30) &= ~4U;
        }
    } else {
        *(f32 *)(a0 + 0x40) = 20.0f;
        *(f32 *)(a0 + 0x3c) = 26.0f;
        switch (*(s32 *)(r6 + 0x49c)) {
            case 0x64: p = base + 0x310; break;
            case 0x65: p = base + 0x3a0; break;
            case 0x63: p = base + 0x280; break;
            default: p = NULL; break;
        }
        *(void **)(a0 + 0x4c) = p;
        if (*(s32 *)(r6 + 0x514) != 0) {
            *(u32 *)(a0 + 0x30) |= 4U;
        }
    }
    *(void **)(r6 + 0x6f4) = *(void **)(a0 + 0x4c);
    func_801c2558(a0, a1);
}

s32 func_80230648(u8 *a0) {
    if (*(s32 *)(a0 + 0x98) == 0) {
        *(s32 *)(a0 + 0x98) = 1;
    }
    return 2;
}
