#include <common.h>

extern "C" {

typedef f32 Mtx[3][4];

extern u8 *gp;
extern void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z);
extern void PSMTXScale(Mtx m, f32 x, f32 y, f32 z);
extern void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);
extern void func_8005f82c(s32 id, const Mtx m, f32 frame);

void func_800b2394(s32 camId, u8 *eff);

void func_800b2394(s32 camId, u8 *eff) {
    (void)camId;
    u8 *data = *(u8 **)(eff + 0xc);
    f32 dt = *(f32 *)(gp + 0x1c);
    Mtx mBase, mTrans, mOut, mScale;
    PSMTXTrans(mBase, *(f32 *)(data + 8), *(f32 *)(data + 0xc), *(f32 *)(data + 0x10));
    PSMTXScale(mScale, *(f32 *)(data + 0x14), *(f32 *)(data + 0x14), 1.0f);
    s32 i;
    u8 *p = data;
    for (i = 0; i < 30; i++, p += 0x10) {
        if (*(u8 *)(p + 0x40) != 0) {
            PSMTXTrans(mTrans, *(f32 *)(p + 0x44), *(f32 *)(p + 0x48), 0.0f);
            PSMTXConcat(mBase, mTrans, mOut);
            PSMTXConcat(mOut, mScale, mOut);
            func_8005f82c(*(s32 *)(data + 0x38), mOut, *(f32 *)(p + 0x4c) - dt);
        }
    }
    if (*(u8 *)(data + 0x34) != 0) {
        PSMTXTrans(mTrans, *(f32 *)(data + 0x1c), *(f32 *)(data + 0x20), 0.0f);
        PSMTXConcat(mBase, mTrans, mOut);
        PSMTXConcat(mOut, mScale, mOut);
        func_8005f82c(*(s32 *)(data + 0x18), mOut, *(f32 *)(data + 0x2c) - dt);
    }
}

} // extern "C"
