#include <common.h>

extern "C" {

extern u8 *camGetPtr(s32 id);
extern s32 func_800611cc(void);
extern s32 rand(void);
extern s32 irand(s32 max);
extern void func_800b1128(s32 type, f32 x, f32 y, f32 z, f32 scale);
extern u8 *gp;

void func_800aec00(u8 *eff);

void func_800aec00(u8 *eff) {
    u8 *data = *(u8 **)(eff + 0xc);
    u8 *cam = camGetPtr(5);
    if (func_800611cc() != 0) {
        return;
    }
    *(f32 *)(data + 0) -= *(f32 *)(gp + 0x1c);
    if (*(f32 *)(data + 0) < 0.0f) {
        f32 x = (*(f32 *)(cam + 0x168) - 250.0f) + (f32)(rand() % 500);
        f32 y = (*(f32 *)(cam + 0x16c) - 250.0f) + (f32)(rand() % 500);
        f32 z = (*(f32 *)(cam + 0x170) + (f32)irand(500)) - 250.0f;
        if (y > 620.0f) {
            func_800b1128(irand(2), x, y, z, 1.0f);
        }
        *(f32 *)(data + 0) = (f32)(irand(0x3c) + 0x14);
    }
}

} // extern "C"
