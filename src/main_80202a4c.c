#include <common.h>

s32 func_80202a4c(void *a0, u8 *a1, s32 a2, s32 a3);
s32 func_80202a4c(void *a0, u8 *a1, s32 a2, s32 a3) {
    u8 *n = *(u8 **)(a1 + 0x388);
    (void)a0;
    (void)a2;
    if (*(s32 *)(n + 0x520) != 0) {
        return 3;
    }
    if (a3 != 10) {
        return 4;
    }
    if (*(s32 *)(n + 0x518) == 0) {
        return 4;
    }
    *(s32 *)(n + 0x524) = 1;
    return 3;
}
