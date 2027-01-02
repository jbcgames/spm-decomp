#include <common.h>

s32 func_80220614(u8 *a0);
s32 func_8022069c(u8 *a0);
void func_802206b0(u8 *a0);
void func_80220744(u8 *a0, s32 a1);

extern u8 lbl_804b7380[];

s32 func_80220614(u8 *a0) {
    u8 *r4 = *(u8 **)(a0 + 0x168);
    u8 *base = lbl_804b7380;
    if (*(s32 *)(r4 + 0x52c) != 0) {
        *(void **)(r4 + 0x8c) = base + 0x210;
        if ((*(u32 *)(r4 + 0x10) & 3U) != 0) {
            *(void **)(r4 + 0x8c) = base + 0x290;
        }
    } else if (*(s32 *)(r4 + 0x544) != 0) {
        *(void **)(r4 + 0x8c) = base + 0x100;
        if ((*(u32 *)(r4 + 0x10) & 3U) != 0) {
            *(void **)(r4 + 0x8c) = base + 0x188;
        }
    } else {
        *(void **)(r4 + 0x8c) = base;
        if ((*(u32 *)(r4 + 0x10) & 3U) != 0) {
            *(void **)(r4 + 0x8c) = base + 0x80;
        }
    }
    return 2;
}

s32 func_8022069c(u8 *a0) {
    u8 *r4 = *(u8 **)(a0 + 0x168);
    *(s32 *)(r4 + 0x32c) = 0;
    return 2;
}

void func_802206b0(u8 *a0) {
    u8 *base = lbl_804b7380;
    *(f32 *)(a0 + 0x90) = 0.0f;
    if ((*(u32 *)(a0 + 8) & 0x40U) == 0) {
        if (*(s32 *)(a0 + 0x52c) != 0) {
            *(void **)(a0 + 0x8c) = base + 0x210;
            if ((*(u32 *)(a0 + 0x10) & 3U) != 0) {
                *(void **)(a0 + 0x8c) = base + 0x290;
            }
        } else if (*(s32 *)(a0 + 0x544) != 0) {
            *(void **)(a0 + 0x8c) = base + 0x100;
            if ((*(u32 *)(a0 + 0x10) & 3U) != 0) {
                *(void **)(a0 + 0x8c) = base + 0x188;
            }
        } else {
            *(void **)(a0 + 0x8c) = base;
            if ((*(u32 *)(a0 + 0x10) & 3U) != 0) {
                *(void **)(a0 + 0x8c) = base + 0x80;
            }
        }
    }
}

void func_80220744(u8 *a0, s32 a1) {
    u8 *base = lbl_804b7380;
    if (a1 != 4) {
        *(f32 *)(a0 + 0x90) = 0.0f;
    }
    if ((*(u32 *)(a0 + 8) & 0x40U) == 0) {
        if (*(s32 *)(a0 + 0x52c) != 0) {
            *(void **)(a0 + 0x8c) = base + 0x210;
            if ((*(u32 *)(a0 + 0x10) & 3U) != 0) {
                *(void **)(a0 + 0x8c) = base + 0x290;
            }
        } else if (*(s32 *)(a0 + 0x544) != 0) {
            *(void **)(a0 + 0x8c) = base + 0x100;
            if ((*(u32 *)(a0 + 0x10) & 3U) != 0) {
                *(void **)(a0 + 0x8c) = base + 0x188;
            }
        } else {
            *(void **)(a0 + 0x8c) = base;
            if ((*(u32 *)(a0 + 0x10) & 3U) != 0) {
                *(void **)(a0 + 0x8c) = base + 0x80;
            }
        }
    }
}
