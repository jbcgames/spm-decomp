#include <common.h>

extern "C" {

extern void effDelete(u8 *eff);
extern f32 dispCalcZ(f32 *pos);
extern void dispEntry(s32 camId, s32 renderMode, f32 order, void *cb, void *param);
extern void func_800bc214(s32 camId, void *param);
extern u8 lbl_80409c40[];

void func_800bc06c(u8 *eff);

void func_800bc06c(u8 *eff) {
    u8 *data = *(u8 **)(eff + 0xc);
    f32 pos[3];
    pos[0] = *(f32 *)(data + 4);
    pos[1] = *(f32 *)(data + 8);
    pos[2] = *(f32 *)(data + 0xc);
    *(s32 *)(data + 0x24) = (s32)((16.0f * (f32)*(s32 *)(data + 0x10)) / (f32)*(s32 *)(data + 0x2c));
    *(s32 *)(data + 0x28) = (s32)((16.0f * (f32)(*(s32 *)(data + 0x10) + 1)) / (f32)*(s32 *)(data + 0x2c));
    if (*(s32 *)(data + 0x28) > 15) {
        *(s32 *)(data + 0x28) = 15;
    }
    if ((u32)*(s32 *)(data + 0x10) < 30U) {
        *(f32 *)(data + 0x18) = (f32)lbl_80409c40[*(s32 *)(data + 0x10) * 2 + 0] / 128.0f;
        *(f32 *)(data + 0x1c) = (f32)lbl_80409c40[*(s32 *)(data + 0x10) * 2 + 1] / 128.0f;
    } else {
        *(f32 *)(data + 0x18) = 2.0f;
        *(f32 *)(data + 0x1c) = 1.2000000476837158f;
    }
    *(s32 *)(data + 0x10) += 1;
    if (*(s32 *)(data + 0x10) > *(s32 *)(data + 0x2c)) {
        effDelete(eff);
        return;
    }
    dispEntry(5, 0xa, dispCalcZ(pos), (void *)func_800bc214, eff);
}

} // extern "C"
