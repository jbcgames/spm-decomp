#include <common.h>

extern "C" {

typedef f32 Mtx[3][4];

extern u8 *gp;
extern u8 *camGetPtr(s32 id);
extern void PSMTXRotRad(Mtx m, char axis, f32 rad);
extern void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z);
extern void PSMTXScale(Mtx m, f32 x, f32 y, f32 z);
extern void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);
extern void func_8005fb68(s32 mode);
extern void func_8005f82c(s32 id, const Mtx m, f32 frame);

void func_800b2814(s32 camId, u8 *eff);

void func_800b2814(s32 camId, u8 *eff) {
    f32 dt = *(f32 *)(gp + 0x1c);
    u8 *data = *(u8 **)(eff + 0xc);
    Mtx mBase, mTmp, mOut, mRot;
    u8 *cam = camGetPtr(camId);
    PSMTXRotRad(mRot, 'y', 0.01745329238474369f * (-*(f32 *)(cam + 0x180)));
    PSMTXTrans(mBase, *(f32 *)(data + 4), *(f32 *)(data + 8), *(f32 *)(data + 0xc));
    PSMTXConcat(mBase, mRot, mBase);
    PSMTXTrans(mTmp, 0.0f, 0.0f, 10.0f);
    PSMTXConcat(mBase, mTmp, mBase);
    PSMTXScale(mTmp, *(f32 *)(data + 0x10), *(f32 *)(data + 0x10), 1.0f);
    PSMTXConcat(mBase, mTmp, mBase);
    PSMTXRotRad(mTmp, 'z', 0.01745329238474369f * *(f32 *)(data + 0x14));
    PSMTXConcat(mBase, mTmp, mBase);
    func_8005fb68(0);
    s32 i;
    u8 *p = data;
    for (i = 0; i < 5; i++, p += 0x10) {
        PSMTXTrans(mTmp, *(f32 *)(p + 0x24), *(f32 *)(p + 0x28), 0.0f);
        PSMTXConcat(mBase, mTmp, mOut);
        func_8005f82c(*(s32 *)(data + 0x18), mOut, *(f32 *)(data + 0x20) - dt);
    }
    func_8005fb68(-1);
}

} // extern "C"
