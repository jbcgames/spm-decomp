#include <common.h>

extern "C" {

typedef f32 Mtx[3][4];

extern u8 *camGetPtr(s32 id);
extern void PSMTXRotRad(Mtx m, s8 axis, f32 rad);
extern void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z);
extern void PSMTXScale(Mtx m, f32 x, f32 y, f32 z);
extern void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);
extern void func_8005fb68(s32 a0);
extern void func_8005f82c(s32 id, Mtx m, f32 frame);

void func_800a33b8(s32 camId, u8 *eff);

void func_800a33b8(s32 camId, u8 *eff) {
    u8 *data = *(u8 **)(eff + 0xc);
    u8 *cam = camGetPtr(camId);
    Mtx m, mTmp, m2, mCam;
    PSMTXRotRad(mCam, 'y', 0.01745329238474369f * (-*(f32 *)(cam + 0x180)));
    PSMTXTrans(m, *(f32 *)(data + 4), *(f32 *)(data + 8), *(f32 *)(data + 0xc));
    if (*(s16 *)(data + 0) == 0) {
        PSMTXConcat(m, mCam, m);
    }
    PSMTXTrans(mTmp, 0.0f, 0.0f, 10.0f);
    PSMTXConcat(m, mTmp, m);
    PSMTXScale(mTmp, *(f32 *)(data + 0x10), *(f32 *)(data + 0x14), *(f32 *)(data + 0x10));
    PSMTXConcat(m, mTmp, m);
    PSMTXRotRad(mTmp, 'z', 0.01745329238474369f * *(f32 *)(data + 0x18));
    PSMTXConcat(m, mTmp, m);
    func_8005fb68(0);
    func_8005f82c(*(s32 *)(data + 0x24), m, (f32)(*(s32 *)(data + 0x2c) - 1));
    PSMTXRotRad(mTmp, 'y', 0.01745329238474369f * *(f32 *)(data + 0x1c));
    PSMTXConcat(m, mTmp, m2);
    func_8005f82c(*(s32 *)(data + 0x20), m2, (f32)(*(s32 *)(data + 0x2c) - 1));
    func_8005fb68(-1);
}

} // extern "C"
