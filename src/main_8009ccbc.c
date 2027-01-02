#include <common.h>

extern "C" {

typedef f32 Mtx[3][4];

u8 *camGetPtr(s32);
void PSMTXRotRad(Mtx, s8, f32);
void PSMTXTrans(Mtx, f32, f32, f32);
void PSMTXScale(Mtx, f32, f32, f32);
void PSMTXConcat(Mtx, Mtx, Mtx);
void func_8005f82c(s32, Mtx, f32);

void func_8009ccbc(s32 camId, u8 *eff);

void func_8009ccbc(s32 camId, u8 *eff) {
    u8 *w = *(u8 **)(eff + 0xc);
    Mtx mTrans, mTemp, mSub, mScaled, mRot;
    s32 i;
    u8 *p;

    PSMTXRotRad(mRot, 'y', 0.01745329238474369f * -*(f32 *)(camGetPtr(camId) + 0x180));
    PSMTXTrans(mTrans, *(f32 *)(w + 0), *(f32 *)(w + 4), *(f32 *)(w + 8));
    PSMTXConcat(mTrans, mRot, mTrans);
    PSMTXScale(mTemp, *(f32 *)(w + 0xc), *(f32 *)(w + 0xc), 1.0f);
    PSMTXConcat(mTrans, mTemp, mScaled);

    if (*(f32 *)(w + 0xc) != 0.0f) {
        p = w;
        for (i = 0; i < 6; i++, p += 0x18) {
            if (*(u16 *)(p + 0x100) != 0 && *(f32 *)(p + 0x104) > 0.0f) {
                PSMTXTrans(mTemp, *(f32 *)(p + 0x108), *(f32 *)(p + 0x10c), -10.0f);
                PSMTXConcat(mScaled, mTemp, mTemp);
                func_8005f82c(*(s32 *)(w + 0xf0), mTemp, *(f32 *)(p + 0x104) - 1.0f);
            }
        }
    }

    if (*(f32 *)(w + 0xc) != 0.0f && *(u16 *)(w + 0x198) != 0) {
        PSMTXTrans(mTemp, 0.0f, 0.0f, -10.0f);
        PSMTXConcat(mScaled, mTemp, mTemp);
        func_8005f82c(*(s32 *)(w + 0x190), mTemp, *(f32 *)(w + 0x19c) - 1.0f);
    }

    p = w;
    for (i = 0; i < 2; i++, p += 0x14) {
        if (*(u16 *)(p + 0x1bc) != 0) {
            PSMTXTrans(mTemp, 0.0f, 0.0f, -10.0f);
            PSMTXConcat(mTrans, mTemp, mSub);
            PSMTXScale(mTemp, *(f32 *)(p + 0x1c4), *(f32 *)(p + 0x1c4), 1.0f);
            PSMTXConcat(mSub, mTemp, mSub);
            PSMTXRotRad(mTemp, 'z', 0.01745329238474369f * *(f32 *)(p + 0x1c8));
            PSMTXConcat(mSub, mTemp, mSub);
            func_8005f82c(((s32 *)(w + 0x1a0))[*(s32 *)(p + 0x1cc)], mSub, *(f32 *)(p + 0x1c0) - 1.0f);
        }
    }

    if (*(f32 *)(w + 0xc) != 0.0f) {
        p = w;
        for (i = 0; i < 8; i++, p += 0x18) {
            if (*(u16 *)(p + 0x30) != 0 && *(f32 *)(p + 0x34) > 0.0f) {
                PSMTXTrans(mTemp, *(f32 *)(p + 0x38), *(f32 *)(p + 0x3c), 0.1f * (f32)i + 10.0f);
                PSMTXConcat(mScaled, mTemp, mTemp);
                func_8005f82c(*(s32 *)(w + 0x20), mTemp, *(f32 *)(p + 0x34) - 1.0f);
            }
        }
    }
}

}
