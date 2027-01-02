#include <common.h>

extern "C" {

extern void effDelete(u8 *eff);
extern void func_800c7944(s32 a0, f32 x, f32 y, f32 z, f32 scale);
extern void func_800c9860(s32 a0, s32 a1, f32 x, f32 y);
extern void dispSetCurScissor(s32 id);
extern f32 dispCalcZ(f32 *pos);
extern void dispEntry(s32 camId, s32 renderMode, f32 order, void *cb, void *param);
extern void func_80098b98(s32 camId, void *param);

void func_800989c8(u8 *eff);

void func_800989c8(u8 *eff) {
    u8 *data = *(u8 **)(eff + 0xc);
    if (*(u16 *)(eff + 0) & 4) {
        *(u16 *)(eff + 0) &= ~4;
        effDelete(eff);
        return;
    }
    if (*(s32 *)(data + 0x14) > *(s32 *)(data + 0x18)) {
        effDelete(eff);
        return;
    }
    if (*(s32 *)(data + 0) == 2 && *(s32 *)(data + 0x14) == (*(s32 *)(data + 0x18) >> 2)) {
        func_800c7944(0x1a, *(f32 *)(data + 4), *(f32 *)(data + 8), *(f32 *)(data + 0xc), 2.0f * *(f32 *)(data + 0x10));
        if (*(u8 *)(data + 0x30) == 0) {
            func_800c9860(0, *(u8 *)(data + 0x31) != 0, (f32)*(s16 *)(data + 0x32), (f32)*(s16 *)(data + 0x34));
        }
    }
    *(s32 *)(data + 0x14) += 1;
    f32 pos[3];
    f32 pos2[3];
    pos[0] = *(f32 *)(data + 4);
    pos[1] = *(f32 *)(data + 8);
    pos[2] = *(f32 *)(data + 0xc);
    pos2[0] = pos[0];
    pos2[1] = pos[1];
    pos2[2] = pos[2];
    if (*(s32 *)(data + 0x2c) >= 0) {
        dispSetCurScissor(*(s32 *)(data + 0x2c));
    }
    s32 type = *(s32 *)(data + 0);
    s32 cond = 0;
    if (type == 1 && *(s32 *)(data + 0x14) < 0x19) {
        cond = 1;
    }
    s32 zOff = (cond != 0) ? 4 : (type == 2);
    dispEntry(*(s32 *)(data + 0x38), 0xb, dispCalcZ(pos2) + (f32)zOff, (void *)func_80098b98, eff);
}

} // extern "C"
