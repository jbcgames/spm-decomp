#include <common.h>

s32 func_802227ac(u8 *evt);
s32 func_802227ac(u8 *evt) {
    u8 *n = *(u8 **)(evt + 0x168);
    if (*(s32 *)(n + 0x518) == 0) {
        return 2;
    }
    if (__fabs(*(f32 *)(n + 0x2a0) - *(f32 *)(n + 0x2e0)) <= 1.0f &&
        __fabs(*(f32 *)(n + 0x2a8) - *(f32 *)(n + 0x2e8)) <= 1.0f) {
        *(s32 *)(n + 0x518) = 0;
    } else {
        *(s32 *)(n + 0x518) = 1;
    }
    return 2;
}
