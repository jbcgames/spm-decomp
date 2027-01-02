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

u8* camGetPtr(s32);
void func_8005fb68(s32);
void func_8005f82c(s32, Mtx34, f32);

void func_800a2484(s32 camId, u8* eff);

void func_800a2484(s32 camId, u8* eff) {
    u8* w = *(u8**)(eff + 0xc);
    Mtx34 base, tmp, draw, rot;
    PSMTXRotRad(rot, 'y', 0.017453292f * -*(f32*)(camGetPtr(camId) + 0x180));
    PSMTXTrans(base, *(f32*)(w + 0x4), *(f32*)(w + 0x8), *(f32*)(w + 0xc));
    PSMTXConcat(base, rot, base);
    PSMTXTrans(tmp, 0.0f, 0.0f, 10.0f);
    PSMTXConcat(base, tmp, base);
    PSMTXScale(tmp, *(f32*)(w + 0x10), *(f32*)(w + 0x10), 1.0f);
    PSMTXConcat(base, tmp, base);
    if (*(s32*)(w + 0x0) == 0) {
        func_8005fb68(0);
    }
    u8* p = w;
    for (s32 i = 0; i < 3; i++, p += 0x14) {
        if (*(s32*)(p + 0x2c) > 0) {
            PSMTXTrans(tmp, *(f32*)(p + 0x1c), *(f32*)(p + 0x20), 0.0f);
            PSMTXConcat(base, tmp, draw);
            func_8005f82c(*(s32*)(w + 0x14), draw, (f32)(*(s32*)(p + 0x2c) - 1));
        }
    }
    p = w;
    for (s32 i = 0; i < 3; i++, p += 0x14) {
        if (*(s32*)(p + 0x70) > 0) {
            PSMTXTrans(tmp, *(f32*)(p + 0x60), *(f32*)(p + 0x64), 0.0f);
            PSMTXConcat(base, tmp, draw);
            func_8005f82c(*(s32*)(w + 0x58), draw, (f32)(*(s32*)(p + 0x70) - 1));
        }
    }
    p = w;
    for (s32 i = 0; i < 2; i++, p += 0x14) {
        if (*(s32*)(p + 0xb4) > 0) {
            PSMTXTrans(tmp, *(f32*)(p + 0xa4), *(f32*)(p + 0xa8), 0.0f);
            PSMTXConcat(base, tmp, draw);
            func_8005f82c(*(s32*)(w + 0x9c), draw, (f32)(*(s32*)(p + 0xb4) - 1));
        }
    }
    func_8005fb68(-1);
}
}
