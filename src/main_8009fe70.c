#include <common.h>

extern "C" {
typedef struct { u8 r, g, b, a; } GXColor;
typedef struct { f32 x, y, z; } Vec;
typedef float Mtx34[3][4];
void PSMTXTrans(Mtx34, f32, f32, f32);
void PSMTXScale(Mtx34, f32, f32, f32);
void PSMTXRotRad(Mtx34, char, f32);
void PSMTXConcat(const Mtx34, const Mtx34, Mtx34);
void PSMTXMultVecSR(const Mtx34, const Vec*, Vec*);
f32 PSVECDotProduct(const Vec*, const Vec*);
void PSVECCrossProduct(const Vec*, const Vec*, Vec*);
void PSVECSubtract(const Vec*, const Vec*, Vec*);

void effDelete(void*);
f32 frand(f32);
s32 irand(s32);
void sincosf(f32, f32*, f32*);
f32 dispCalcZ(void*);
void dispEntry(s32, s32, f32, void*, void*);
void func_800a00c8(s32, void*);

void func_8009fe70(u8* eff);

void func_8009fe70(u8* eff) {
    u8* w = *(u8**)(eff + 0xc);
    if (*(u16*)(eff + 0x0) & 4) {
        *(u16*)(eff + 0x0) &= ~4;
        effDelete(eff);
        return;
    }
    *(s32*)(w + 0xc) += 1;
    u8* p = w;
    for (s32 i = 0; i < 4; i++) {
        if (*(s32*)(p + 0x38) > *(s32*)(w + 0x1c)) {
            f32 ang = frand(360.0f);
            f32 rad = 100.0f + frand(50.0f);
            f32 s, c;
            sincosf(ang, &s, &c);
            *(f32*)(p + 0x20) = rad * s;
            *(f32*)(p + 0x24) = 130.0f + frand(20.0f);
            *(f32*)(p + 0x28) = rad * c;
            *(s32*)(p + 0x38) = -irand(4);
            *(f32*)(p + 0x2c) = 3.0f * -s;
            *(f32*)(p + 0x30) = -1.0f;
            *(f32*)(p + 0x34) = 3.0f * -c;
        }
        *(s32*)(p + 0x38) += 1;
        if (*(s32*)(p + 0x38) > 0) {
            *(f32*)(p + 0x20) += *(f32*)(p + 0x2c);
            *(f32*)(p + 0x24) += *(f32*)(p + 0x30);
            *(f32*)(p + 0x28) += *(f32*)(p + 0x34);
            *(f32*)(p + 0x2c) *= 0.98f;
            *(f32*)(p + 0x30) *= 1.04f;
            *(f32*)(p + 0x34) *= 0.98f;
        }
        p += 0x20;
    }
    Vec pos;
    pos.x = *(f32*)(w + 0x0);
    pos.y = *(f32*)(w + 0x4);
    pos.z = *(f32*)(w + 0x8);
    Vec pos2 = pos;
    f32 z = dispCalcZ(&pos2);
    dispEntry(5, 0xd, z, (void*)func_800a00c8, eff);
}
}
