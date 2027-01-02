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

void func_800a4164(s32 camId, u8* eff);

void func_800a4164(s32 camId, u8* eff) {
    u8* w = *(u8**)(eff + 0xc);
    Mtx34 base, tmp, draw, sc, rotY;
    PSMTXRotRad(rotY, 'y', 0.017453292f * -*(f32*)(camGetPtr(camId) + 0x180));
    PSMTXTrans(base, *(f32*)(w + 0x4), *(f32*)(w + 0x8), *(f32*)(w + 0xc));
    PSMTXConcat(base, rotY, base);
    PSMTXTrans(tmp, 0.0f, 0.0f, 10.0f);
    PSMTXConcat(base, tmp, base);
    PSMTXRotRad(tmp, 'z', 0.017453292f * *(f32*)(w + 0x14));
    PSMTXConcat(base, tmp, base);
    PSMTXScale(sc, *(f32*)(w + 0x10), *(f32*)(w + 0x10), 1.0f);
    func_8005fb68(0);

    u8* p = w;
    for (s32 i = 0; i < 0x1e; i++, p += 0x10) {
        if (*(u8*)(p + 0x3c) != 0) {
            PSMTXTrans(tmp, *(f32*)(p + 0x40), *(f32*)(p + 0x44), 0.0f);
            PSMTXConcat(base, tmp, draw);
            PSMTXConcat(draw, sc, draw);
            func_8005f82c(*(s32*)(w + 0x34), draw, (f32)(*(s32*)(p + 0x48) - 1));
        }
    }
    p = w;
    for (s32 i = 0; i < 0x1e; i++, p += 0x18) {
        if (*(u8*)(p + 0x228) != 0) {
            PSMTXTrans(tmp, *(f32*)(p + 0x22c), *(f32*)(p + 0x230), 0.0f);
            PSMTXConcat(base, tmp, draw);
            PSMTXConcat(draw, sc, draw);
            func_8005f82c(*(s32*)(w + 0x220), draw, (f32)(*(s32*)(p + 0x23c) - 1));
        }
    }
    PSMTXTrans(tmp, *(f32*)(w + 0x1c), *(f32*)(w + 0x20), 0.0f);
    PSMTXConcat(base, tmp, draw);
    PSMTXConcat(draw, sc, draw);
    func_8005f82c(*(s32*)(w + 0x18), draw, (f32)(*(s32*)(w + 0x2c) - 1));
    func_8005fb68(-1);
}
}
