#include <common.h>

extern "C" {

typedef struct Vec {
    f32 x, y, z;
} Vec;

extern u8 *lbl_805aea10;
extern u8 lbl_804c7698[];

extern u8 *npcGetPartById(u8 *, s32);
extern void animPoseSetAnim(s32, const char *, s32);
extern void spsndSFXOn_3D(const char *, Vec *);
extern f32 intplGetValue(s32, s32, s32, f32, f32);
extern f32 compAngle(f32, f32);
extern f64 fabs(f64);

s32 func_8022d81c(u8 *evt, s32 isFirst);

s32 func_8022d81c(u8 *evt, s32 isFirst) {
    u8 *base = lbl_805aea10;
    u8 *w = base + 0x644;
    u8 *part = npcGetPartById(*(u8 **)(base + 0x20), 2);
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 i;
    s32 active;

    if (isFirst) {
        *(s32 *)(w + 0x360) = 1;
        for (i = 0; i < 18; i++) {
            u8 *s = w + i * 0x30;
            u8 *tbl = lbl_804c7698 + i * 0x20;
            *(s32 *)(s + 4) = 0;
            *(f32 *)(s + 8) = *(f32 *)(part + 8) + *(f32 *)(tbl + 0);
            *(f32 *)(s + 0xc) = *(f32 *)(part + 0xc) + *(f32 *)(tbl + 4);
            *(f32 *)(s + 0x10) = *(f32 *)(part + 0x10) + *(f32 *)(tbl + 8);
            *(u32 *)(s + 0) &= ~1;
        }
        *(u32 *)(w + 0x364) |= 2;
        for (i = 0; i < 7; i++) {
            animPoseSetAnim(*(s32 *)(lbl_805aea10 + 4 + i * 4), "Z_1", 1);
        }
        spsndSFXOn_3D("SFX_EVT_KHANA_DIE1", (Vec *)(npc + 0x2a0));
    }

    active = 0;
    for (i = 0; i < 18; i++) {
        u8 *s = w + i * 0x30;
        switch (*(s32 *)(s + 4)) {
            case 0:
                *(f32 *)(s + 0x28) = 0.0f;
                *(f32 *)(s + 0x2c) = intplGetValue(5, i, 17, 0.0f, 3.0f);
                *(s32 *)(s + 4) = 1;
            case 1:
                *(f32 *)(s + 0x28) += *(f32 *)(npc + 0x444);
                if (*(f32 *)(s + 0x28) >= *(f32 *)(s + 0x2c)) {
                    *(f32 *)(s + 0x28) = 0.0f;
                    *(s32 *)(s + 4) = 2;
                }
                active = 1;
                break;
            case 2:
                if ((f64)*(f32 *)(s + 0xc) >= -100.0) {
                    f32 dt = *(f32 *)(npc + 0x444);
                    f32 t;
                    f32 dy;
                    if (fabs((f64)compAngle(*(f32 *)(s + 0x20), 180.0f)) <= (f64)(180.0f * dt)) {
                        *(f32 *)(s + 0x20) = 180.0f;
                    } else if (*(f32 *)(s + 0x20) < 180.0f) {
                        *(f32 *)(s + 0x20) += 180.0f * dt;
                    } else {
                        *(f32 *)(s + 0x20) -= 180.0f * dt;
                    }
                    t = *(f32 *)(s + 0x28);
                    dy = -686.0f * ((t + dt) * (t + dt) - t * t);
                    if (dy < -300.0f * dt) {
                        dy = -300.0f * dt;
                    }
                    *(f32 *)(s + 0x28) = t + dt;
                    *(f32 *)(s + 0xc) += dy;
                    active = 1;
                } else {
                    *(s32 *)(s + 4) = 3;
                    *(u32 *)(s + 0) |= 1;
                }
                break;
        }
    }

    return active ? 0 : 2;
}

}
