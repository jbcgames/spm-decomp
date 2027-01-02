#include <common.h>

extern "C" {

extern u8 *lbl_805ae9fc;
extern u8 *__memAlloc(s32 heap, s32 size);
extern void *memset(void *s, s32 c, u32 n);
extern s32 func_801ef600(void);

s32 func_801ef744(u8 *evt, s32 isFirstCall);

s32 func_801ef744(u8 *evt, s32 isFirstCall)
{
    u8 *wp;
    (void)evt;
    if (isFirstCall != 0) {
        lbl_805ae9fc = __memAlloc(1, 0x30c);
        memset(lbl_805ae9fc, 0, 0x30c);
        *(f32 *)(lbl_805ae9fc + 0x308) = 3.0f;
        wp = lbl_805ae9fc;
    } else {
        wp = lbl_805ae9fc;
    }
    if (func_801ef600() == 0) {
        return 0;
    }
    *(s32 *)(wp + 0) = 2;
    *(s32 *)(lbl_805ae9fc + 0) = 3;
    return 2;
}

} // extern "C"
