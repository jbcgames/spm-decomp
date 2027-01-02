#include <common.h>

s32 func_801f724c(void *a0, u8 *a1, s32 a2, s32 a3, s32 a4);
s32 func_801f724c(void *a0, u8 *a1, s32 a2, s32 a3, s32 a4) {
    u8 *n = *(u8 **)(a1 + 0x388);
    (void)a0;
    (void)a3;
    if (a4 <= 0) {
        switch (a2) {
        case 28:
        case 29:
            if (*(s32 *)(n + 0x2f8) == 1 || *(s32 *)(n + 0x2f8) == 2) {
                return 1;
            }
            break;
        }
    }
    return 4;
}

s32 func_801f728c(void *a0, u8 *a1, s32 a2, s32 a3, s32 a4);
s32 func_801f728c(void *a0, u8 *a1, s32 a2, s32 a3, s32 a4) {
    u8 *n = *(u8 **)(a1 + 0x388);
    (void)a0;
    (void)a3;
    if (a4 <= 0) {
        switch (a2) {
        case 28:
        case 29:
            if (*(s32 *)(n + 0x2f8) == 1 || *(s32 *)(n + 0x2f8) == 2) {
                return 1;
            }
            break;
        }
    }
    return 4;
}
