#include <common.h>

extern u8 lbl_804d8850[];
extern u8 lbl_804d8960[];

s32 func_80230c2c(u8 *evt);
s32 func_80230c2c(u8 *evt) {
    u8 *n = *(u8 **)(evt + 0x168);
    if (*(u8 **)(n + 0x8c) != lbl_804d8850 && *(u8 **)(n + 0x8c) != lbl_804d8960) {
        return 2;
    }
    if (*(s32 *)(n + 0x18) == 0x11) {
        *(f32 *)(n + 0x2a4) += 24.0f;
    }
    return 2;
}
