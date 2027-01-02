#include <common.h>

extern "C" {

typedef f32 Mtx[3][4];

extern u8 *marioGetPtr(void);
extern u8 *camGetPtr(s32 id);
extern s32 camCheck3d(s32 id);
extern f32 angleABf(f32 x1, f32 z1, f32 x2, f32 z2);
extern void PSMTXIdentity(Mtx m);
extern void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z);
extern void PSMTXRotRad(Mtx m, s8 axis, f32 rad);
extern void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);
extern u8 lbl_804c7698[];

void func_8022c0c4(s32 a0, u8 *src, f32 *outPos, s32 idx, f32 *outAng);

void func_8022c0c4(s32 a0, u8 *src, f32 *outPos, s32 idx, f32 *outAng) {
    (void)a0;
    u8 *mario = marioGetPtr();
    u8 *cam = camGetPtr(*(s32 *)(mario + 0x120));
    if (camCheck3d(*(s32 *)(mario + 0x120)) != 0) {
        *outAng = -angleABf(*(f32 *)(cam + 0x15c), *(f32 *)(cam + 0x164), *(f32 *)(src + 8), *(f32 *)(src + 0x10));
    } else {
        *outAng = -*(f32 *)(cam + 0x180);
    }
    outPos[0] = *(f32 *)(src + 8);
    outPos[1] = *(f32 *)(src + 0xc);
    outPos[2] = *(f32 *)(src + 0x10);
    u8 *tbl = lbl_804c7698 + (idx << 5);
    f32 t = *(f32 *)(src + 0x14);
    f32 inv = 1.0f - t;
    f32 off[3];
    off[0] = t * *(f32 *)(tbl + 0) + inv * *(f32 *)(tbl + 0xc);
    off[1] = t * *(f32 *)(tbl + 4) + inv * *(f32 *)(tbl + 0x10);
    off[2] = t * *(f32 *)(tbl + 8) + inv * *(f32 *)(tbl + 0x14);
    Mtx m, mT, mR;
    PSMTXIdentity(m);
    PSMTXTrans(mT, off[0], off[1], off[2]);
    PSMTXConcat(mT, m, m);
    PSMTXRotRad(mR, 'y', 0.01745329238474369f * *outAng);
    PSMTXConcat(mR, m, m);
    off[0] = m[0][3];
    off[1] = m[1][3];
    off[2] = m[2][3];
    outPos[0] += off[0];
    outPos[1] += off[1];
    outPos[2] += off[2];
}

} // extern "C"
