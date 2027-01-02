#include <common.h>

s32 func_80215128(u8 *n);
s32 func_80215128(u8 *n) {
    if (*(s32 *)(n + 0x510) == 2) {
        return 0;
    }
    if (*(s32 *)(n + 0x10c) == 0x1d) {
        return 0;
    }
    if (*(s32 *)(n + 0x2f8) == 1) {
        return 0;
    }
    if (*(s32 *)(n + 0x2f8) == 2) {
        if (*(s32 *)(n + 0x54c) != 0) {
            return 0;
        }
        if (*(s32 *)(n + 0x520) != 0) {
            return 1;
        }
    }
    return 0;
}
