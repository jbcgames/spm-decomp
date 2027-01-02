#include <common.h>

extern "C" {

typedef f32 Mtx[3][4];

extern u8 *camGetPtr(s32 id);
extern void PSMTXRotRad(Mtx m, char axis, f32 rad);
extern void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z);
extern void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);
extern void func_8005f82c(s32 id, const Mtx m, f32 frame);

void func_800a00c8(s32 camId, u8 *eff);

void func_800a00c8(s32 camId, u8 *eff) {
    u8 *data = *(u8 **)(eff + 0xc);
    Mtx m1, m2, mRot;
    u8 *cam = camGetPtr(camId);
    PSMTXRotRad(mRot, 'y', 0.01745329238474369f * (-*(f32 *)(cam + 0x180)));
    PSMTXTrans(m1, *(f32 *)(data + 0), *(f32 *)(data + 4), *(f32 *)(data + 8));
    func_8005f82c(*(s32 *)(data + 0x14), m1, (f32)(*(s32 *)(data + 0xc) - 1));
    s32 i;
    u8 *p = data;
    for (i = 0; i < 4; i++, p += 0x20) {
        if (*(s32 *)(p + 0x38) > 0 && *(u8 *)(p + 0x3c) != 0) {
            PSMTXTrans(m2, *(f32 *)(p + 0x20), *(f32 *)(p + 0x24), *(f32 *)(p + 0x28));
            PSMTXConcat(m1, m2, m2);
            PSMTXConcat(m2, mRot, m2);
            func_8005f82c(*(s32 *)(data + 0x18), m2, (f32)(*(s32 *)(p + 0x38) - 1));
        }
    }
}

} // extern "C"
