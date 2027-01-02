#include <common.h>

s32 func_802331c0(void *a0, u8 *a1, s32 a2, s32 a3, s32 a4);
s32 func_8023322c(void *a0, u8 *a1, s32 a2, s32 a3, s32 a4);

s32 func_802331c0(void *a0, u8 *a1, s32 a2, s32 a3, s32 a4) {
    u8 *r3 = *(u8 **)(a1 + 0x388);
    (void)a0;
    (void)a2;
    if (a4 <= 0) {
        switch (a3) {
            case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
            case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15:
            case 16: case 17: case 22: case 23: case 24: case 25: case 26:
            case 31: case 36:
                if (*(s32 *)(r3 + 0x2f8) == 1) {
                    return 1;
                }
                break;
            case 27:
                break;
            default:
                break;
        }
    }
    return 4;
}

s32 func_8023322c(void *a0, u8 *a1, s32 a2, s32 a3, s32 a4) {
    u8 *r3 = *(u8 **)(a1 + 0x388);
    (void)a0;
    (void)a2;
    if (a4 <= 0) {
        switch (a3) {
            case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
            case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15:
            case 16: case 17: case 22: case 23: case 24: case 25: case 26:
            case 28: case 29: case 30: case 31: case 36:
                if (*(s32 *)(r3 + 0x2f8) == 1) {
                    return 1;
                }
                break;
            default:
                break;
        }
    }
    return 4;
}
