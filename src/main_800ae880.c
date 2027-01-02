#include <common.h>

extern "C" {

extern u8 *camGetPtr(s32 id);
extern void mapGetBlend(u8 *col);
extern s32 rand(void);
extern s32 irand(s32 max);
extern void func_800b08d0(s32 type, f32 x1, f32 y1, f32 z1, f32 x2, f32 y2, f32 z2, f32 w);
extern u8 *gp;

void func_800ae880(u8 *eff);

void func_800ae880(u8 *eff) {
    u8 *data = *(u8 **)(eff + 0xc);
    u8 *cam = camGetPtr(5);
    u8 col[4];
    mapGetBlend(col);
    if (col[3] == 0) {
        return;
    }
    *(f32 *)(data + 0) -= *(f32 *)(gp + 0x1c);
    if (*(f32 *)(data + 0) < 0.0f) {
        f32 y = 300.0f + *(f32 *)(cam + 0x16c);
        f32 x = (*(f32 *)(cam + 0x168) - 500.0f) + (f32)(rand() % 500);
        f32 z = (*(f32 *)(cam + 0x170) + (f32)irand(500)) - 250.0f;
        func_800b08d0(irand(2), x, y, z, 500.0f + x, y - 500.0f, z, 4.0f);
        *(f32 *)(data + 0) = (f32)(irand(0x3c) + 0x14);
    }
}

} // extern "C"
