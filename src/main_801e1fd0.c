#include <common.h>

extern u8 *lbl_805ae9f0;

s32 func_801e1fd0(void);
s32 func_801e1fd0(void) {
    *(s32 *)(lbl_805ae9f0 + 0x80) = 0;
    return 2;
}

s32 func_801e1fe4(void);
s32 func_801e1fe4(void) {
    *(s32 *)(lbl_805ae9f0 + 0x70) = 0;
    *(s32 *)(lbl_805ae9f0 + 0x48) = 0;
    return 2;
}
