#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern s32 marioCheck3d(void);
extern f32 func_801318bc(void);
extern f32 func_801317a0(void);
extern s32 func_8012b498(void);

s32 func_801e717c(u8 *box);

s32 func_801e717c(u8 *box) {
    u8 *mario = marioGetPtr();
    s32 is3d = 1;
    if (marioCheck3d() == 0) {
        is3d = 0;
    }
    f32 h = 5.0f + func_801318bc();
    func_801317a0();
    if (func_8012b498() != 0) {
        h *= 0.1f;
    }
    if (box == 0) {
        return 0;
    }
    if (*(f32 *)(mario + 0x5c) <= *(f32 *)(box + 4) - 0.5f * *(f32 *)(box + 0x10) ||
        *(f32 *)(mario + 0x5c) >= *(f32 *)(box + 4) + 0.5f * *(f32 *)(box + 0x10)) {
        return 0;
    }
    if (is3d == 1) {
        if (*(f32 *)(mario + 0x64) <= *(f32 *)(box + 0xc) - 0.5f * *(f32 *)(box + 0x18) ||
            *(f32 *)(mario + 0x64) >= *(f32 *)(box + 0xc) + 0.5f * *(f32 *)(box + 0x18)) {
            return 0;
        }
    }
    if (*(f32 *)(mario + 0x60) + 0.8f * h <= *(f32 *)(box + 8) ||
        *(f32 *)(mario + 0x60) >= *(f32 *)(box + 8) + 0.95f * *(f32 *)(box + 0x14)) {
        return 0;
    }
    return 1;
}

} // extern "C"
