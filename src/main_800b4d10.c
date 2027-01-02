#include <common.h>

extern "C" {

extern void mapGetBlend(u8 *col);
extern void effDelete(u8 *eff);
extern f32 frand(f32 max);
extern u8 *func_800b4ae0(f32 x, f32 y, f32 z, f32 vx, f32 vy);
extern void spsndSFXOn_3D(const char *name, f32 *pos);
extern f32 dispCalcZ(f32 *pos);
extern void dispEntry(s32 camId, s32 renderMode, f32 order, void *cb, void *param);
extern s32 func_800633fc(void);
extern void func_800b5318(s32 camId, void *param);
extern void func_800b57b8(s32 camId, void *param);
extern char lbl_8032a820[];

void func_800b4d10(u8 *eff);

void func_800b4d10(u8 *eff) {
    u8 *data = *(u8 **)(eff + 0xc);
    u8 col[4];
    mapGetBlend(col);
    if (col[3] == 0) {
        return;
    }
    if (*(u16 *)(eff + 0) & 4) {
        *(u16 *)(eff + 0) &= ~4;
        effDelete(eff);
        return;
    }
    if (*(s32 *)(data + 0) > *(s32 *)(data + 0x20)) {
        *(s32 *)(data + 4) = 0;
        *(s32 *)(data + 0) = 0;
        return;
    }
    if (*(s32 *)(data + 4) < 4 && *(s32 *)(data + 4) >= 0) {
        if (*(s32 *)(data + 0) >= *(s32 *)(data + 4) * 20 + 120) {
            f32 vx = frand(3.0f) - 1.5f;
            f32 vy = frand(6.0f) - 3.0f;
            *(u8 **)(data + 0x24) = func_800b4ae0(*(f32 *)(data + 8), *(f32 *)(data + 0xc), *(f32 *)(data + 0x10), vx, vy);
            f32 sfxPos[3];
            sfxPos[0] = *(f32 *)(data + 8);
            sfxPos[1] = *(f32 *)(data + 0xc);
            sfxPos[2] = *(f32 *)(data + 0x10);
            spsndSFXOn_3D(lbl_8032a820 + 0x32, sfxPos);
            *(s32 *)(data + 4) += 1;
        }
    }
    *(s32 *)(data + 0) += 1;
    f32 pos[3];
    f32 pos2[3];
    pos[0] = *(f32 *)(data + 8);
    pos[1] = *(f32 *)(data + 0xc);
    pos[2] = *(f32 *)(data + 0x10);
    pos2[0] = pos[0];
    pos2[1] = pos[1];
    pos2[2] = pos[2];
    dispEntry(5, 0xd, dispCalcZ(pos2), (void *)func_800b5318, eff);
    if (func_800633fc() >= 0) {
        dispEntry(1, 0xd, dispCalcZ(pos2), (void *)func_800b57b8, eff);
    }
}

} // extern "C"
