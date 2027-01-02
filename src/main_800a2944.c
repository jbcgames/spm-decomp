#include <common.h>

extern "C" {

extern void effDelete(u8 *eff);
extern f32 dispCalcZ(f32 *pos);
extern void dispEntry(s32 camId, s32 renderMode, f32 order, void *cb, void *param);
extern void func_800a2ad0(s32 camId, void *param);

void func_800a2944(u8 *eff);

void func_800a2944(u8 *eff) {
    u8 *data = *(u8 **)(eff + 0xc);
    if (*(u16 *)(eff + 0) & 4) {
        *(u16 *)(eff + 0) &= ~4;
        effDelete(eff);
        return;
    }
    *(s32 *)(data + 0x40) += 1;
    for (s32 i = 0; i < 4; i++) {
        u8 *p = data + i * 0x34;
        *(f32 *)(p + 0x44) += *(f32 *)(p + 0x4c);
        *(f32 *)(p + 0x48) += *(f32 *)(p + 0x50);
        *(f32 *)(p + 0x50) -= 0.15000000596046448f;
        *(f32 *)(p + 0x60) += *(f32 *)(p + 0x6c);
        *(f32 *)(p + 0x64) += *(f32 *)(p + 0x70);
        *(f32 *)(p + 0x68) += *(f32 *)(p + 0x74);
    }
    if (*(s32 *)(data + 0x40) > *(s32 *)(data + 0x3c)) {
        effDelete(eff);
        return;
    }
    *(s32 *)(data + 0x40) += 1;
    f32 pos[3];
    f32 pos2[3];
    pos[0] = *(f32 *)(data + 4);
    pos[1] = *(f32 *)(data + 8);
    pos[2] = *(f32 *)(data + 0xc);
    pos2[0] = pos[0];
    pos2[1] = pos[1];
    pos2[2] = pos[2];
    dispEntry(5, 0xd, dispCalcZ(pos2), (void *)func_800a2ad0, eff);
}

} // extern "C"
