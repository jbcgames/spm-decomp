#include <common.h>

extern "C" {

typedef f32 Mtx[3][4];

extern void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z);
extern void PSMTXScale(Mtx m, f32 x, f32 y, f32 z);
extern void PSMTXRotRad(Mtx m, char axis, f32 rad);
extern void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);
extern void animPoseMain(s32 id);
extern void animPoseDrawMtx(s32 id, const Mtx m, s32 xlu, f32 f1, f32 f2);

void func_800d0330(s32 camId, u8 *eff);

void func_800d0330(s32 camId, u8 *eff) {
    (void)camId;
    u8 *data = *(u8 **)(eff + 0xc);
    if (*(s32 *)(data + 0x10) == -1) {
        return;
    }
    Mtx m1, mScale, mRot;
    PSMTXTrans(m1, *(f32 *)(data + 0), *(f32 *)(data + 4), *(f32 *)(data + 8));
    PSMTXScale(mScale, *(f32 *)(data + 0xc), *(f32 *)(data + 0xc), *(f32 *)(data + 0xc));
    PSMTXRotRad(mRot, 'z', 0.01745329238474369f * (f32)*(s16 *)(data + 0x18));
    PSMTXConcat(m1, mRot, m1);
    PSMTXRotRad(mRot, 'y', 0.01745329238474369f * (f32)*(s16 *)(data + 0x16));
    PSMTXConcat(m1, mRot, m1);
    PSMTXConcat(m1, mScale, m1);
    animPoseMain(*(s32 *)(data + 0x10));
    animPoseDrawMtx(*(s32 *)(data + 0x10), m1, 1, 0.0f, 2.5f);
    animPoseDrawMtx(*(s32 *)(data + 0x10), m1, 2, 0.0f, 2.5f);
    animPoseDrawMtx(*(s32 *)(data + 0x10), m1, 3, 0.0f, 2.5f);
}

} // extern "C"
