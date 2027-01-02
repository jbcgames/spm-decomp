#include <common.h>

extern "C" {

typedef f32 Mtx[3][4];
typedef struct { u8 r, g, b, a; } Color4;

extern void PSMTXScale(Mtx m, f32 x, f32 y, f32 z);
extern f32 reviseAngle(f32 a);
extern void PSMTXRotRad(Mtx m, s8 axis, f32 rad);
extern void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);
extern void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z);
extern void animPoseSetFlagF0On(s32 id, u32 flag);
extern void animPoseSetMaterialEvtColor(s32 id, Color4 col);
extern void animPoseDrawMtx(s32 id, Mtx m, s32 a2, f32 a3, f32 a4);
extern u8 lbl_805b65d8;
extern u8 lbl_805b65d9;
extern u8 lbl_805b65da;

void func_8024d374(s32 camId, u8 *eff);

void func_8024d374(s32 camId, u8 *eff) {
    (void)camId;
    u8 *data = *(u8 **)(eff + 0xc);
    if (*(s32 *)(data + 0x1c) < 0 || *(u8 *)(data + 0x38) == 0) {
        return;
    }
    Mtx m, mRot, mTrans;
    f32 s = 5.0f * *(f32 *)(data + 0x30);
    PSMTXScale(m, s, s, s);
    PSMTXRotRad(mRot, 'y', 0.01745329238474369f * reviseAngle(*(f32 *)(data + 0x34)));
    PSMTXConcat(mRot, m, m);
    if (*(u8 *)(data + 0x39) != 0) {
        PSMTXRotRad(mRot, 'z', 3.1415927410125732f);
        PSMTXConcat(mRot, m, m);
        PSMTXTrans(mTrans, *(f32 *)(data + 0x20), 40.0f + *(f32 *)(data + 0x24), 0.0f);
        PSMTXConcat(mTrans, m, m);
    } else {
        PSMTXTrans(mTrans, *(f32 *)(data + 0x20), *(f32 *)(data + 0x24), 0.0f);
        PSMTXConcat(mTrans, m, m);
    }
    animPoseSetFlagF0On(*(s32 *)(data + 0x1c), 0x2000);
    animPoseSetMaterialEvtColor(*(s32 *)(data + 0x1c), (Color4){ lbl_805b65d8, lbl_805b65d9, lbl_805b65da, *(u8 *)(data + 0x38) });
    animPoseDrawMtx(*(s32 *)(data + 0x1c), m, 1, 0.0f, 1.0f);
    animPoseDrawMtx(*(s32 *)(data + 0x1c), m, 2, 0.0f, 1.0f);
    animPoseDrawMtx(*(s32 *)(data + 0x1c), m, 3, 0.0f, 1.0f);
}

} // extern "C"
