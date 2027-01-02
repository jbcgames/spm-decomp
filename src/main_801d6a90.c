#include <common.h>

extern u8 lbl_8042f768[];

s32 func_801d6a90(u8 *evt);
s32 func_801d6a90(u8 *evt) {
    u8 *n = *(u8 **)(evt + 0x168);
    if (*(u8 **)(n + 0x8c) == lbl_8042f768) {
        *(s32 *)(n + 0x510) = 1;
    } else {
        *(s32 *)(n + 0x510) = 0;
    }
    return 2;
}
