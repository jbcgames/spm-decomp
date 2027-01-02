#include <common.h>

extern "C" {

extern void effDelete(u8 *eff);
extern f32 dispCalcZ(f32 *pos);
extern void dispEntry(s32 camId, s32 renderMode, f32 order, void *cb, void *param);
extern void func_800aadbc(s32 camId, void *param);

void func_800aac34(u8 *eff);

void func_800aac34(u8 *eff) {
    s32 alive = 0;
    u8 *data = *(u8 **)(eff + 0xc);
    if (*(u16 *)(eff + 0) & 4) {
        *(u16 *)(eff + 0) &= ~4;
        effDelete(eff);
        return;
    }
    if (*(s32 *)(data + 0x1c) > *(s32 *)(data + 0x18)) {
        effDelete(eff);
        return;
    }
    u8 *p = data;
    s32 i = 0;
    while (i < *(s32 *)(data + 0xb60)) {
        if (*(s8 *)(p + 0x33) != 0) {
            alive++;
            *(s16 *)(p + 0x20) += *(s8 *)(p + 0x2c);
            *(s16 *)(p + 0x22) += *(s8 *)(p + 0x2d);
            *(s16 *)(p + 0x24) += *(s8 *)(p + 0x2e);
            *(s16 *)(p + 0x26) += *(s8 *)(p + 0x2f);
            *(s16 *)(p + 0x28) += *(s8 *)(p + 0x30);
            *(s16 *)(p + 0x2a) += *(s8 *)(p + 0x31);
            if (*(s8 *)(p + 0x2d) > -128) {
                *(s8 *)(p + 0x2d) -= 1;
            }
        }
        p += 0x14;
        i++;
    }
    if (alive == 0) {
        effDelete(eff);
        return;
    }
    *(s32 *)(data + 0x1c) += 1;
    f32 pos[3];
    f32 pos2[3];
    pos[0] = *(f32 *)(data + 4);
    pos[1] = *(f32 *)(data + 8);
    pos[2] = *(f32 *)(data + 0xc);
    pos2[0] = pos[0];
    pos2[1] = pos[1];
    pos2[2] = pos[2];
    dispEntry(5, 0xd, dispCalcZ(pos2), (void *)func_800aadbc, eff);
}

} // extern "C"
