#include <common.h>

extern "C" {

extern u8 *gp;
extern u8 *camGetPtr(s32 id);
extern s32 func_800611cc(void);
extern s32 rand(void);
extern s32 irand(s32 max);
extern void func_800b1d6c(s32 a0, f32 x, f32 y, f32 z, f32 scale);

void func_800aedc0(u8 *eff);

void func_800aedc0(u8 *eff) {
    u8 *data = *(u8 **)(eff + 0xc);
    u8 *cam = camGetPtr(5);
    if (func_800611cc() != 0) {
        return;
    }
    *(f32 *)(data + 0) -= *(f32 *)(gp + 0x1c);
    if (*(f32 *)(data + 0) < 0.0f) {
        f32 y = 300.0f + *(f32 *)(cam + 0x16c);
        f32 x = (*(f32 *)(cam + 0x168) - 500.0f) + (f32)(rand() % 500);
        f32 rz = (f32)irand(500);
        func_800b1d6c(0, 500.0f + x, y - 500.0f, (*(f32 *)(cam + 0x170) + rz) - 250.0f, 1.0f);
        *(f32 *)(data + 0) = (f32)(irand(60) + 20);
    }
}

} // extern "C"
