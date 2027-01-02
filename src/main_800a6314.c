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
void func_8005f9e8(s32, GXColor, GXColor, f32);
void func_8005f82c(s32, Mtx34, f32);

void func_800a6314(s32 camId, u8* eff);

void func_800a6314(s32 camId, u8* eff) {
    u8* w = *(u8**)(eff + 0xc);
    Mtx34 base, tmp, draw, rotY;
    PSMTXRotRad(rotY, 'y', 0.017453292f * -*(f32*)(camGetPtr(camId) + 0x180));
    PSMTXTrans(base, *(f32*)(w + 0x4), *(f32*)(w + 0x8), *(f32*)(w + 0xc));
    PSMTXConcat(base, rotY, base);
    PSMTXScale(tmp, *(f32*)(w + 0x10), *(f32*)(w + 0x10), 1.0f);
    PSMTXConcat(base, tmp, base);
    PSMTXTrans(tmp, 0.0f, 0.0f, 10.0f);
    PSMTXConcat(base, tmp, draw);

    GXColor c1 = {0xff, 0xff, 0xff, 0xff};
    GXColor c2 = {0xff, 0xcc, 0x00, 0xff};
    func_8005f9e8(0x11, c1, c2, 3.0f);
    func_8005f82c(*(s32*)(w + 0x108 + *(s32*)(w + 0x118) * 4), draw, (f32)(*(s32*)(w + 0x114) - 1));
    func_8005f9e8(-1, c1, c2, 3.0f);

    u8* p = w;
    for (s32 i = 0; i < 6; i++, p += 0x18) {
        if (*(u8*)(p + 0x78) != 0 && *(s32*)(p + 0x7c) > 0) {
            PSMTXTrans(tmp, *(f32*)(p + 0x80), *(f32*)(p + 0x84), 20.0f);
            PSMTXConcat(base, tmp, draw);
            func_8005f82c(*(s32*)(w + 0x6c), draw, (f32)(*(s32*)(p + 0x7c) - 1));
        }
    }
    p = w;
    for (s32 i = 0; i < 3; i++, p += 0x18) {
        if (*(u8*)(p + 0x24) != 0 && *(s32*)(p + 0x28) > 0) {
            PSMTXTrans(tmp, 0.0f, 0.0f, 30.0f);
            PSMTXConcat(base, tmp, draw);
            func_8005f82c(*(s32*)(w + 0x18), draw, (f32)(*(s32*)(p + 0x28) - 1));
        }
    }
}
}
