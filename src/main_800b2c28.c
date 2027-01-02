#include <common.h>

extern "C" {

typedef struct {
    f32 x, y, z;
} Vec;

extern u8 *gp;
u8 *camGetPtr(s32 id);
s32 irand(s32 max);
f32 dispCalcZ(Vec *v);
void dispEntry(s32 camId, s32 renderMode, f32 z, void (*cb)(s32, void *), void *param);
void func_800b2f08(s32 camId, void *param);

void func_800b2c28(u8 *eff);

void func_800b2c28(u8 *eff) {
    u8 *work = *(u8 **)(eff + 0xc);
    u8 *cam = camGetPtr(5);
    f32 dt = *(f32 *)(gp + 0x1c);
    u8 *p = work;
    s32 i;

    for (i = 0; i < 3; i++) {
        f32 camX = *(f32 *)(cam + 0x168);
        f32 px = *(f32 *)(p + 0x10);
        if (px < camX - 600.0f) {
            *(f32 *)(p + 0x10) = camX + 600.0f;
        } else if (px > camX + 600.0f) {
            *(f32 *)(p + 0x10) = camX - 600.0f;
        }

        f32 camY = *(f32 *)(cam + 0x16c);
        if (*(f32 *)(p + 0x14) < camY - 200.0f) {
            *(f32 *)(p + 0x14) = camY + 300.0f;
        }

        if (*(f32 *)(p + 0xc) > *(f32 *)(work + 0x4)) {
            *(f32 *)(p + 0xc) = 0.0f;
            *(f32 *)(p + 0x10) = *(f32 *)(cam + 0x168) + (f32)irand(800) - 400.0f;
            *(f32 *)(p + 0x14) = *(f32 *)(cam + 0x16c) + (f32)irand(200) - 100.0f;
            *(f32 *)(p + 0x18) = *(f32 *)(work + 0x8) + (f32)i;
            *(f32 *)(p + 0x1c) = 1.0f;
        }

        camX = *(f32 *)(cam + 0x168);
        px = *(f32 *)(p + 0x10);
        if (px < (camX - 600.0f) + 128.0f) {
            *(f32 *)(p + 0x1c) = (px - (camX - 600.0f)) / 128.0f;
        } else if (px > (camX + 600.0f) - 128.0f) {
            *(f32 *)(p + 0x1c) = ((camX + 600.0f) - px) / 128.0f;
        } else {
            *(f32 *)(p + 0x1c) = 1.0f;
        }

        if (*(f32 *)(p + 0x1c) < 0.0f) {
            *(f32 *)(p + 0x1c) = 0.0f;
        } else if (*(f32 *)(p + 0x1c) > 1.0f) {
            *(f32 *)(p + 0x1c) = 1.0f;
        }

        *(f32 *)(p + 0xc) += dt;
        p += 0x14;
    }

    Vec pos = {0.0f, 0.0f, 0.0f};
    pos.z = *(f32 *)(work + 0x8);
    Vec zpos = pos;
    dispEntry(5, 9, dispCalcZ(&zpos), func_800b2f08, eff);
}

}
