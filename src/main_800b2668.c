#include <common.h>

extern "C" {

extern void effDelete(u8 *eff);
extern s32 func_800611cc(void);
extern f32 dispCalcZ(f32 *pos);
extern void dispEntry(s32 camId, s32 renderMode, f32 order, void *cb, void *param);
extern void func_800b2814(s32 camId, void *param);
extern u8 *gp;

void func_800b2668(u8 *eff);

void func_800b2668(u8 *eff) {
    u8 *data = *(u8 **)(eff + 0xc);
    f32 dt = *(f32 *)(gp + 0x1c);
    if (*(u16 *)(eff + 0) & 4) {
        *(u16 *)(eff + 0) &= ~4;
        effDelete(eff);
        return;
    }
    if (*(f32 *)(data + 0x20) > *(f32 *)(data + 0x1c)) {
        effDelete(eff);
        return;
    }
    for (s32 i = 0; i < 5; i++) {
        u8 *p = data + i * 0x10;
        *(f32 *)(p + 0x24) += dt * *(f32 *)(p + 0x2c);
        *(f32 *)(p + 0x28) += dt * *(f32 *)(p + 0x30);
        *(f32 *)(p + 0x30) -= 0.10000000149011612f * dt;
    }
    *(f32 *)(data + 0x20) += dt;
    if (func_800611cc() == 0) {
        f32 pos2[3];
        f32 pos[3];
        pos[0] = *(f32 *)(data + 4);
        pos[1] = *(f32 *)(data + 8);
        pos[2] = *(f32 *)(data + 0xc);
        pos2[0] = pos[0];
        pos2[1] = pos[1];
        pos2[2] = pos[2];
        dispEntry(5, 0xd, dispCalcZ(pos2), (void *)func_800b2814, eff);
    }
}

} // extern "C"
