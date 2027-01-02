#include <common.h>

extern "C" {

typedef f32 Mtx[3][4];

typedef struct GXColor {
    u8 r, g, b, a;
} GXColor;

typedef struct TrailEntry {
    s32 active;
    s32 age;
    f32 x;
    f32 y;
    f32 angle;
    f32 scale;
    s32 flipped;
} TrailEntry;

extern u8 *gp;

extern void PSMTXScale(Mtx, f32, f32, f32);
extern f32 reviseAngle(f32);
extern void PSMTXRotRad(Mtx, char, f32);
extern void PSMTXConcat(Mtx, Mtx, Mtx);
extern void PSMTXTrans(Mtx, f32, f32, f32);
extern void animPoseSetFlagF0On(s32, u32);
extern void animPoseSetMaterialEvtColor(s32, GXColor);
extern void animPoseDrawMtx(s32, Mtx, s32, f32, f32);

void func_8024d690(s32 camId, u8 *eff);

void func_8024d690(s32 camId, u8 *eff) {
    u8 *w = *(u8 **)(eff + 0xc);
    s32 maxAge = (s32)(0.2f * (f32)*(s32 *)(gp + 4));
    s32 idx[3];
    TrailEntry *entries;
    s32 i, j;

    (void)camId;
    if (*(s32 *)(w + 0x1c) < 0) {
        return;
    }

    idx[0] = 0;
    idx[1] = 1;
    idx[2] = 2;
    entries = (TrailEntry *)(w + 0x40);

    for (i = 0; i < 2; i++) {
        for (j = i + 1; j < 3; j++) {
            if (entries[i].age < entries[j].age) {
                TrailEntry tmp = entries[i];
                entries[i] = entries[j];
                entries[j] = tmp;
            }
        }
    }

    for (i = 0; i < 3; i++) {
        TrailEntry *e = &entries[idx[i]];
        Mtx m, mR, mT;
        f32 s;
        u8 alpha;
        GXColor c;

        if (!e->active) {
            continue;
        }
        s = 5.0f * entries[i].scale;
        PSMTXScale(m, s, s, s);
        PSMTXRotRad(mR, 'y', 0.017453292f * reviseAngle(e->angle));
        PSMTXConcat(mR, m, m);
        if (e->flipped) {
            PSMTXRotRad(mR, 'z', 3.1415927410125732f);
            PSMTXConcat(mR, m, m);
            PSMTXTrans(mT, e->x, 40.0f + e->y, 0.0f);
            PSMTXConcat(mT, m, m);
        } else {
            PSMTXTrans(mT, e->x, e->y, 0.0f);
            PSMTXConcat(mT, m, m);
        }

        alpha = (u8)(s32)(128.0f - (128.0f * (f32)e->age) / (f32)maxAge);
        animPoseSetFlagF0On(*(s32 *)(w + 0x1c), 0x2000);
        c.r = 255;
        c.g = 255;
        c.b = 255;
        c.a = alpha;
        animPoseSetMaterialEvtColor(*(s32 *)(w + 0x1c), c);
        animPoseDrawMtx(*(s32 *)(w + 0x1c), m, 1, 0.0f, 1.0f);
    }
}

}
