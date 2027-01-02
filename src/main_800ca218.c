#include <common.h>

extern "C" {

extern u8 *camGetPtr(s32 id);
extern f32 reviseAngle(f32 a);
extern void effDelete(u8 *eff);
extern f32 dispCalcZ(f32 *pos);
extern void dispEntry(s32 camId, s32 renderMode, f32 order, void *cb, void *param);
extern void func_800ca3c4(s32 camId, void *param);

void func_800ca218(u8 *eff);

void func_800ca218(u8 *eff) {
    u8 *p = *(u8 **)(eff + 0xc);
    f32 pos[3];
    pos[0] = *(f32 *)(p + 0);
    pos[1] = *(f32 *)(p + 4);
    pos[2] = *(f32 *)(p + 8);
    for (s32 i = 0; i < *(s32 *)(eff + 8); i++, p += 0x44) {
        if (*(s32 *)(p + 0x28) != 0) {
            *(s32 *)(p + 0x28) -= 1;
            if (*(s32 *)(p + 0x28) == 0) {
                break;
            }
        }
        if (*(s32 *)(p + 0x24) >= 0) {
            *(f32 *)(p + 0) += *(f32 *)(p + 0x18);
            *(f32 *)(p + 4) += *(f32 *)(p + 0x1c);
            *(f32 *)(p + 8) += *(f32 *)(p + 0x20);
        }
        u8 *cam = camGetPtr(5);
        *(f32 *)(p + 0x34) = -*(f32 *)(cam + 0x180);
        *(f32 *)(p + 0x2c) += *(f32 *)(p + 0x30);
        *(f32 *)(p + 0x2c) = reviseAngle(*(f32 *)(p + 0x2c));
        *(f32 *)(p + 0x30) *= 0.800000011920929f;
        if (*(s32 *)(p + 0x24) < 10) {
            *(f32 *)(p + 0xc) *= 0.5f;
            *(f32 *)(p + 0x10) *= 0.5f;
            *(f32 *)(p + 0x14) *= 0.5f;
            *(f32 *)(p + 0x18) = *(f32 *)(p + 0xc);
            *(f32 *)(p + 0x1c) = *(f32 *)(p + 0x10);
            *(f32 *)(p + 0x20) = *(f32 *)(p + 0x14);
        }
        *(s32 *)(p + 0x24) -= 1;
        if (*(s32 *)(p + 0x24) < 0) {
            *(s32 *)(p + 0x3c) -= 1;
            if (*(s32 *)(p + 0x3c) < 0) {
                effDelete(eff);
                return;
            }
        }
    }
    dispEntry(5, 7, dispCalcZ(pos), (void *)func_800ca3c4, eff);
}

} // extern "C"
