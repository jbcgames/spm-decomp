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

void func_8005f82c(s32, Mtx34, f32);
void func_8005fc48(s32, f32, f32);

void func_8025340c(s32 camId, u8* eff);

void func_8025340c(s32 camId, u8* eff) {
    (void)camId;
    u8* w = *(u8**)(eff + 0xc);
    Mtx34 mtx, tmp;
    PSMTXTrans(mtx, *(f32*)(w + 0x0), *(f32*)(w + 0x4), *(f32*)(w + 0x8));
    PSMTXScale(tmp, 2.0f, 2.0f, 1.0f);
    PSMTXConcat(mtx, tmp, mtx);
    PSMTXTrans(tmp, *(f32*)(w + 0x60), 0.0f, 0.0f);
    PSMTXConcat(mtx, tmp, mtx);
    func_8005f82c(*(s32*)(w + 0x10), mtx, (f32)(*(s32*)(w + 0x14) - 1));
    if (*(s32*)(w + 0x5c) == 1 && *(s32*)(w + 0x3c) != 0) {
        func_8005f82c(*(s32*)(w + 0x38), mtx, (f32)(*(s32*)(w + 0x3c) - 1));
    }
    s32 i;
    if (*(s32*)(w + 0x40) != 0) i = 0;
    else if (*(s32*)(w + 0x44) != 0) i = 1;
    else if (*(s32*)(w + 0x48) != 0) i = 2;
    else if (*(s32*)(w + 0x4c) != 0) i = 3;
    else if (*(s32*)(w + 0x50) != 0) i = 4;
    else if (*(s32*)(w + 0x54) != 0) i = 5;
    else i = 6;

    s32* p = (s32*)(w + i * 4);
    for (; i < 7; i++, p++) {
        s32 d = p[0x10];
        func_8005fc48(1, 0.2f * (f32)(d % 5), 0.5f * -(f32)(d / 5));
        func_8005f82c(p[6], mtx, (f32)(*(s32*)(w + 0x34) - 1));
    }
    func_8005fc48(0, 0.0f, 0.0f);
}
}
