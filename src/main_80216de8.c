#include <common.h>

extern u8 lbl_804ade88[][0x70];

s32 func_80216de8(u8 *evt);
s32 func_80216de8(u8 *evt) {
    u8 *n = *(u8 **)(evt + 0x168);
    if (*(s32 *)(n + 0x530) == 0) {
        if (*(s32 *)(n + 0x534) != 0) {
            *(u8 **)(n + 0x8c) = lbl_804ade88[2];
            if (*(u32 *)(n + 0x10) & 3U) {
                *(u8 **)(n + 0x8c) = lbl_804ade88[3];
            }
        } else {
            *(u8 **)(n + 0x8c) = lbl_804ade88[0];
            if (*(u32 *)(n + 0x10) & 3U) {
                *(u8 **)(n + 0x8c) = lbl_804ade88[1];
            }
        }
    }
    return 2;
}
