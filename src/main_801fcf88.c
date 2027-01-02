#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;
typedef f32 Mtx[3][4];

extern f64 sin(f64 x);
extern f32 reviseAngle(f32 angle);
extern void PSMTXRotRad(Mtx m, char axis, f32 rad);
extern void PSMTXIdentity(Mtx m);
extern void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z);
extern void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);

void func_801fcf88(s32 mode, u8 *npc, Vec *pos, f32 f1, f32 f2);

void func_801fcf88(s32 mode, u8 *npc, Vec *pos, f32 f1, f32 f2) {
    if (mode == 0) {
        pos->x += 3.0f * (f32)sin(0.01745329238474369f * f1);
        return;
    }
    f32 ang = reviseAngle(f2 - 270.0f);
    Mtx mRot, mTrans, mOut;
    f32 off;
    if (*(s32 *)(npc + 0x2ec) == 0) {
        PSMTXRotRad(mRot, 'z', 0.01745329238474369f * ang);
        off = 5.0f * (f32)sin(0.01745329238474369f * f1);
    } else {
        PSMTXRotRad(mRot, 'x', 0.01745329238474369f * ang);
        off = 5.0f * (f32)sin(0.01745329238474369f * (180.0f + f1));
    }
    PSMTXIdentity(mOut);
    PSMTXTrans(mTrans, 0.0f, off, 0.0f);
    PSMTXConcat(mTrans, mOut, mOut);
    PSMTXConcat(mRot, mOut, mOut);
    pos->x += mOut[0][3];
    pos->y += mOut[1][3];
    pos->z += mOut[2][3];
}

} // extern "C"
