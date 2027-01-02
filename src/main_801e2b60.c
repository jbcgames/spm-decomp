#include <common.h>

extern "C" {

extern u8 *lbl_805ae9f0;
extern u8 *marioGetPtr(void);
extern u8 *camGetPtr(s32 id);

void func_801e2b60(void);

void func_801e2b60(void)
{
    u8 *m = marioGetPtr();
    u8 *wp = lbl_805ae9f0;
    u8 *sub = *(u8 **)(wp + 8);
    if (*(s32 *)(wp + 0xc) != 9) {
        return;
    }
    if (*(s32 *)(camGetPtr(5) + 0x158) == 1) {
        if (*(u8 *)(lbl_805ae9f0 + 0x74) == 0) {
            *(u8 *)(lbl_805ae9f0 + 0x74) = 1;
            *(f32 *)(m + 0x64) = *(f32 *)(m + 0xe8) = -200.0f;
        }
    } else {
        f32 d = *(f32 *)(m + 0x64) - *(f32 *)(sub + 0x20);
        if (__fabsf(d) < 100.0f) {
            if (d >= 0.0f) {
                *(f32 *)(m + 0xe8) += 100.0f - d;
                *(f32 *)(m + 0x64) = *(f32 *)(m + 0xe8);
            } else {
                *(f32 *)(m + 0xe8) += -100.0f - d;
                *(f32 *)(m + 0x64) = *(f32 *)(m + 0xe8);
            }
        }
    }
}

} // extern "C"
