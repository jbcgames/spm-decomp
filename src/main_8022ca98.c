#include <common.h>

s32 func_8022ca98(void *a0, s32 a1);
s32 func_8022cb9c(void);

extern u8 *lbl_805aea10;

s32 func_8022ca98(void *a0, s32 a1) {
    s32 ok;
    s32 i;
    u8 *p = lbl_805aea10 + 0x644;
    (void)a0;
    if (a1 != 0) {
        *(u32 *)(p + 0x364) |= 1U;
    }
    ok = 1;
    for (i = 0; i < 18; i++, p += 0x30) {
        if (*(s32 *)(p + 4) != 6) {
            ok = 0;
            break;
        }
    }
    if (ok != 0) {
        return 2;
    }
    return 0;
}

s32 func_8022cb9c(void) {
    u8 *r5 = lbl_805aea10;
    s32 i;
    *(u32 *)(r5 + 0x9a8) &= ~1U;
    for (i = 0; i < 18; i++) {
        *(s32 *)(r5 + 0x648 + i * 0x30) = 7;
    }
    return 2;
}
