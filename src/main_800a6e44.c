#include <common.h>

extern "C" {

typedef struct Vec {
    f32 x, y, z;
} Vec;

typedef f32 Mtx[3][4];

extern u8 *camGetPtr(s32);
extern void PSMTXRotRad(Mtx, char, f32);
extern void func_8005fb74(s32);
extern void PSMTXTrans(Mtx, f32, f32, f32);
extern void func_8005f82c(void *, Mtx, f32);
extern f32 PSVecMag(const Vec *);
extern void PSVECNormalize(const Vec *, Vec *);
extern void PSVECScale(const Vec *, Vec *, f32);
extern void PSMTXMultVec(Mtx, const Vec *, Vec *);
extern void PSVECCrossProduct(const Vec *, const Vec *, Vec *);
extern void PSMTXConcat(Mtx, Mtx, Mtx);
extern void PSMTXScale(Mtx, f32, f32, f32);

void func_800a6e44(s32 camId, u8 *eff);

void func_800a6e44(s32 camId, u8 *eff) {
    u8 *w = *(u8 **)(eff + 0xc);
    Mtx mCam;
    Mtx m;
    Mtx mS;
    Mtx mT;
    s32 i;

    PSMTXRotRad(mCam, 'y', -*(f32 *)(camGetPtr(camId) + 0x180) * 0.017453292f);
    if (*(s32 *)(w + 0x2ca)) {
        func_8005fb74(4);
    }

    for (i = 0; i < 64; i++) {
        u8 *p = w + i * 0xa;
        if (*(s16 *)(p + 0x48) != 0) {
            PSMTXTrans(m, 0.125f * (f32)*(s16 *)(p + 0x4c), 0.125f * (f32)*(s16 *)(p + 0x4e), 0.125f * (f32)*(s16 *)(p + 0x50));
            func_8005f82c(*(void **)(w + 0x3c), m, (f32)(*(s16 *)(p + 0x4a) - 1));
        }
    }

    func_8005fb74(0);

    if (*(s32 *)(w + 0x28) != 0) {
        Vec v1, v2, v3;
        f32 sc;

        v1.x = -(*(f32 *)(w + 0x18) - *(f32 *)(w + 0xc));
        v1.y = -(*(f32 *)(w + 0x1c) - *(f32 *)(w + 0x10));
        v1.z = -(*(f32 *)(w + 0x20) - *(f32 *)(w + 0x14));
        sc = (7.0f + PSVecMag(&v1)) / 20.0f;
        PSVECNormalize(&v1, &v1);
        PSVECScale(&v1, &v1, sc);

        v2.x = 0.0f;
        v2.y = 1.0f;
        v2.z = 1.0f;
        PSMTXMultVec(mCam, &v2, &v2);
        PSVECCrossProduct(&v1, &v2, &v3);
        PSVECNormalize(&v3, &v3);
        PSVECCrossProduct(&v1, &v3, &v2);
        PSVECNormalize(&v2, &v2);

        m[0][0] = v3.x;
        m[1][0] = v3.y;
        m[2][0] = v3.z;
        m[0][1] = v1.x;
        m[1][1] = v1.y;
        m[2][1] = v1.z;
        m[0][2] = v2.x;
        m[1][2] = v2.y;
        m[2][2] = v2.z;
        m[0][3] = *(f32 *)(w + 0xc);
        m[1][3] = *(f32 *)(w + 0x10);
        m[2][3] = *(f32 *)(w + 0x14);
        func_8005f82c(*(void **)(w + 4), m, (f32)(*(s32 *)(w + 0x24) - 1));

        PSMTXTrans(m, *(f32 *)(w + 0xc), *(f32 *)(w + 0x10), *(f32 *)(w + 0x14));
        PSMTXConcat(m, mCam, m);
        PSMTXScale(mS, *(f32 *)(w + 0x34), *(f32 *)(w + 0x34), 1.0f);
        PSMTXConcat(m, mS, m);
        func_8005f82c(*(void **)(w + 8), m, (f32)(*(s32 *)(w + 0x24) - 1));

        PSMTXTrans(m, *(f32 *)(w + 0x18), *(f32 *)(w + 0x1c), *(f32 *)(w + 0x20));
        PSMTXConcat(m, mCam, m);
        if (*(s32 *)(w + 0) == 0) {
            PSMTXTrans(mT, 0.0f, 0.0f, -10.0f);
            PSMTXConcat(m, mT, m);
        }
        PSMTXScale(mS, *(f32 *)(w + 0x34), *(f32 *)(w + 0x34), 1.0f);
        PSMTXConcat(m, mS, m);
        func_8005f82c(*(void **)(w + 8), m, (f32)(*(s32 *)(w + 0x24) - 1));
    }
}

}
