#include <common.h>

extern "C" {

extern void effDelete(u8 *eff);
extern f32 dispCalcZ(f32 *pos);
extern void dispEntry(s32 camId, s32 renderMode, f32 order, void *cb, void *param);
extern void func_800bb8c0(s32 camId, void *param);
extern u8 lbl_80409c00[];

void func_800bb6fc(u8 *eff);

void func_800bb6fc(u8 *eff) {
    u8 *data = *(u8 **)(eff + 0xc);
    f32 pos[3];
    pos[0] = *(f32 *)(data + 4);
    pos[1] = *(f32 *)(data + 8);
    pos[2] = *(f32 *)(data + 0xc);
    *(s32 *)(data + 0x30) = (s32)((16.0f * (f32)*(s32 *)(data + 0x1c)) / (f32)*(s32 *)(data + 0x38));
    *(s32 *)(data + 0x34) = (s32)((16.0f * (f32)(*(s32 *)(data + 0x1c) + 1)) / (f32)*(s32 *)(data + 0x38));
    if (*(s32 *)(data + 0x34) > 15) {
        *(s32 *)(data + 0x34) = 15;
    }
    if ((u32)*(s32 *)(data + 0x1c) < 30U) {
        *(f32 *)(data + 0x24) = (f32)lbl_80409c00[*(s32 *)(data + 0x1c) * 2 + 0] / 128.0f;
        *(f32 *)(data + 0x28) = (f32)lbl_80409c00[*(s32 *)(data + 0x1c) * 2 + 1] / 128.0f;
    } else {
        *(f32 *)(data + 0x24) = 1.5f;
        *(f32 *)(data + 0x28) = 0.800000011920929f;
    }
    *(f32 *)(data + 0x18) *= 0.8500000238418579f;
    *(f32 *)(data + 0x10) += *(f32 *)(data + 0x18);
    *(s32 *)(data + 0x1c) += 1;
    if (*(s32 *)(data + 0x1c) > *(s32 *)(data + 0x38)) {
        effDelete(eff);
        return;
    }
    dispEntry(5, 0xb, dispCalcZ(pos), (void *)func_800bb8c0, eff);
}

} // extern "C"
