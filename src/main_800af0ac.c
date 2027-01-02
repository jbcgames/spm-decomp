#include <common.h>

extern "C" {

extern u8 *camGetPtr(s32 id);
extern s32 rand(void);
extern s32 irand(s32 max);
extern void func_800b1d6c(s32 a0, f32 x, f32 y, f32 z, f32 scale);
extern u8 *gp;

void func_800af0ac(u8 *eff);

void func_800af0ac(u8 *eff) {
    u8 *data = *(u8 **)(eff + 0xc);
    u8 *cam = camGetPtr(5);
    *(f32 *)(data + 0) -= *(f32 *)(gp + 0x1c);
    if (*(f32 *)(data + 0) < 0.0f) {
        f32 y = 300.0f + *(f32 *)(cam + 0x16c);
        f32 x = (*(f32 *)(cam + 0x168) - 500.0f) + (f32)(rand() % 500);
        f32 z = (*(f32 *)(cam + 0x170) + (f32)irand(500)) - 250.0f;
        f32 px = 500.0f + x;
        f32 py = y - 500.0f;
        if (px > -330.0f) {
            *(f32 *)(data + 0) = (f32)(irand(0x3c) + 0x14);
        } else {
            func_800b1d6c(0, px, py, z, 1.0f);
            *(f32 *)(data + 0) = (f32)(irand(0x3c) + 0x14);
        }
    }
}

} // extern "C"
