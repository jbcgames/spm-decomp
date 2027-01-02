#include <common.h>

extern "C" {

extern void effDelete(u8 *eff);
extern f64 sin(f64 x);
extern f32 dispCalcZ(f32 *pos);
extern void dispEntry(s32 camId, s32 renderMode, f32 order, void *cb, void *param);
extern void func_800cda04(s32 camId, void *param);
extern u8 lbl_8040a574[];

void func_800cd660(u8 *eff);

void func_800cd660(u8 *eff) {
    u8 *data = *(u8 **)(eff + 0xc);
    u32 type = *(u32 *)(data + 0);
    if (*(u16 *)(eff + 0) & 4) {
        *(u16 *)(eff + 0) &= ~4;
        *(s32 *)(data + 0x20) = 0x10;
    }
    if (*(s32 *)(data + 0x20) < 1000) {
        *(s32 *)(data + 0x20) -= 1;
    }
    if (*(s32 *)(data + 0x20) < 0) {
        effDelete(eff);
        return;
    }
    if (*(s32 *)(data + 0x20) < 0x10) {
        *(u8 *)(data + 0x28) = (u8)((*(s32 *)(data + 0x20) & 0xf) << 4);
    }
    if (type <= 1U) {
        if ((u32)*(s32 *)(data + 0x24) < 15U) {
            *(f32 *)(data + 0x10) = (f32)lbl_8040a574[*(s32 *)(data + 0x24) * 2] / 100.0f;
            *(f32 *)(data + 0x14) = (f32)lbl_8040a574[*(s32 *)(data + 0x24) * 2 + 1] / 100.0f;
        } else {
            *(f32 *)(data + 0x10) = 1.0f;
            *(f32 *)(data + 0x14) = 1.0f - 0.10000000149011612f * (f32)sin((f32)(*(s32 *)(data + 0x24) - 15) * 0.25f);
        }
    }
    *(s32 *)(data + 0x24) += 1;
    f32 pos[3];
    pos[0] = *(f32 *)(data + 4);
    pos[1] = *(f32 *)(data + 8);
    pos[2] = *(f32 *)(data + 0xc);
    s32 mode = (*(u8 *)(data + 0x28) == 0xff) ? 7 : 0xa;
    dispEntry(5, mode, dispCalcZ(pos), (void *)func_800cda04, eff);
}

} // extern "C"
