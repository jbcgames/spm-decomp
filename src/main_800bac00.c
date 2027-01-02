#include <common.h>

extern "C" {

extern void effDelete(u8 *eff);
extern f32 dispCalcZ(f32 *pos);
extern void dispEntry(s32 camId, s32 renderMode, f32 order, void *cb, void *param);
extern void func_800bad84(s32 camId, void *param);

void func_800bac00(u8 *eff);

void func_800bac00(u8 *eff) {
    u8 *data = *(u8 **)(eff + 0xc);
    f32 pos[3];
    pos[0] = *(f32 *)(data + 4);
    pos[1] = *(f32 *)(data + 8);
    pos[2] = *(f32 *)(data + 0xc);
    *(s32 *)(data + 0x2c) = (s32)((14.0f * (f32)*(s32 *)(data + 0x20)) / (f32)*(s32 *)(data + 0x34));
    *(s32 *)(data + 0x30) = (s32)((14.0f * (f32)(*(s32 *)(data + 0x20) + 1)) / (f32)*(s32 *)(data + 0x34));
    if (*(s32 *)(data + 0x30) > 13) {
        *(s32 *)(data + 0x30) = 13;
    }
    *(s32 *)(data + 0x20) += 1;
    if (*(s32 *)(data + 0x20) + 1 > *(s32 *)(data + 0x34)) {
        effDelete(eff);
        return;
    }
    s32 i = 0;
    u8 *p = data;
    while (i < *(s32 *)(eff + 8)) {
        *(f32 *)(p + 0x10) += *(f32 *)(p + 0x18);
        *(f32 *)(p + 0x14) += *(f32 *)(p + 0x1c);
        *(f32 *)(p + 0x1c) *= 0.8999999761581421f;
        i++;
        p += 0x44;
    }
    dispEntry(5, 0xb, dispCalcZ(pos), (void *)func_800bad84, eff);
}

} // extern "C"
