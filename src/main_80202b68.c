#include <common.h>

extern u8 lbl_80489448[];
extern u8 lbl_804894f0[];

s32 func_80202b68(u8 *evt);
s32 func_80202b68(u8 *evt) {
    u8 *n = *(u8 **)(evt + 0x168);
    *(u8 **)(n + 0x8c) = lbl_80489448;
    if (*(s32 *)(n + 0x518) != 0) {
        *(u8 **)(n + 0x8c) = lbl_804894f0;
    }
    return 2;
}
