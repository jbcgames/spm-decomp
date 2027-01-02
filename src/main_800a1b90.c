#include <common.h>

extern "C" {

typedef f32 Mtx[3][4];

extern u8 *camGetPtr(s32 id);
extern void PSMTXRotRad(Mtx m, char axis, f32 rad);
extern void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z);
extern void PSMTXScale(Mtx m, f32 x, f32 y, f32 z);
extern void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);
extern void func_8005fb68(s32 mode);
extern void func_8005f82c(s32 id, const Mtx m, f32 frame);

void func_800a1b90(s32 camId, u8 *eff);

void func_800a1b90(s32 camId, u8 *eff) {
    u8 *data = *(u8 **)(eff + 0xc);
    Mtx m1, m2, mRot;
    u8 *cam = camGetPtr(camId);
    PSMTXRotRad(mRot, 'y', 0.01745329238474369f * (-*(f32 *)(cam + 0x180)));
    PSMTXTrans(m1, *(f32 *)(data + 0), *(f32 *)(data + 4), *(f32 *)(data + 8));
    if (*(u8 *)(data + 0x24) == 0) {
        PSMTXConcat(m1, mRot, m1);
    }
    PSMTXTrans(m2, 0.0f, 0.0f, 10.0f);
    PSMTXConcat(m1, m2, m1);
    PSMTXScale(m2, *(f32 *)(data + 0xc), *(f32 *)(data + 0x10), *(f32 *)(data + 0xc));
    PSMTXConcat(m1, m2, m1);
    PSMTXRotRad(m2, 'z', 0.01745329238474369f * *(f32 *)(data + 0x1c));
    PSMTXConcat(m1, m2, m1);
    if (*(u8 *)(data + 0x24) != 2) {
        func_8005fb68(0);
    }
    func_8005f82c(*(s32 *)(data + 0x20), m1, (f32)(*(s16 *)(data + 0x28) - 1));
    func_8005fb68(-1);
}

} // extern "C"
