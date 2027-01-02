#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern void effDelete(u8 *eff);
extern f32 dispCalcZ(Vec *pos);
extern void dispEntry(s32 camId, s32 renderMode, f32 z, void *cb, void *param);
extern void func_800cac00(s32 camId, void *param);

void func_800caae4(u8 *eff);

void func_800caae4(u8 *eff) {
    u8 *data = *(u8 **)(eff + 0xc);
    Vec pos;
    s32 done = 0;
    s32 i;
    pos.x = *(f32 *)(data + 4);
    pos.y = *(f32 *)(data + 8);
    pos.z = *(f32 *)(data + 0xc);
    data += 0x30;
    for (i = 1; i < *(s32 *)(eff + 8); i++, data += 0x30) {
        if (*(s32 *)(data + 0x24) != 0) {
            *(s32 *)(data + 0x24) -= 1;
        } else {
            *(f32 *)(data + 4) += *(f32 *)(data + 0x10);
            *(f32 *)(data + 0x10) *= 0.97f;
            *(f32 *)(data + 8) = (*(f32 *)(data + 8) + *(f32 *)(data + 0x14)) + 0.3f;
            *(f32 *)(data + 0x14) *= 0.97f;
            *(f32 *)(data + 0x18) *= 0.99f;
            if (*(f32 *)(data + 0x18) < 0.01f) {
                done++;
            }
        }
    }
    if (done >= *(s32 *)(eff + 8) - 1) {
        effDelete(eff);
    } else {
        dispEntry(5, 10, dispCalcZ(&pos), (void *)func_800cac00, eff);
    }
}

} // extern "C"
