#include <common.h>

extern "C" {

typedef f32 Mtx[3][4];

extern u8 *marioGetPtr(void);
extern void mapGetBlend(u8 *rgba);
extern u8 *camGetPtr(s32 id);
extern void PSMTXRotRad(Mtx m, char axis, f32 rad);
extern void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z);
extern void PSMTXScale(Mtx m, f32 x, f32 y, f32 z);
extern void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);
extern void func_8005f82c(s32 id, const Mtx m, f32 frame);

void func_800a8610(s32 camId, u8 *eff);

void func_800a8610(s32 camId, u8 *eff) {
    u8 *data = *(u8 **)(eff + 0xc);
    if (*(u32 *)(marioGetPtr() + 8) & 0x40) {
        return;
    }
    if (*(s16 *)(data + 0x1c) == 1) {
        u8 blend[4];
        mapGetBlend(blend);
        if (blend[3] == 0) {
            return;
        }
    }
    Mtx m1, m2, mRot;
    u8 *cam = camGetPtr(camId);
    PSMTXRotRad(mRot, 'y', 0.01745329238474369f * (-*(f32 *)(cam + 0x180)));
    PSMTXTrans(m1, *(f32 *)(data + 0x38), *(f32 *)(data + 0x3c), *(f32 *)(data + 0x40));
    PSMTXRotRad(m2, 'z', 0.01745329238474369f * *(f32 *)(data + 0x2c));
    PSMTXConcat(m1, m2, m1);
    PSMTXConcat(m1, mRot, m1);
    PSMTXTrans(m2, *(f32 *)(data + 0x44), *(f32 *)(data + 0x48), *(f32 *)(data + 0x4c));
    PSMTXConcat(m1, m2, m1);
    PSMTXScale(m2, *(f32 *)(data + 0x28), *(f32 *)(data + 0x28), 1.0f);
    PSMTXConcat(m1, m2, m1);
    func_8005f82c(*(s32 *)(data + 0x20), m1, (f32)(*(s32 *)(data + 0x24) - 1));
}

} // extern "C"
