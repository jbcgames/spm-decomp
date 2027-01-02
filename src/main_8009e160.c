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
void func_8005f82c(s32, Mtx34, f32);

void func_8009e160(s32 camId, u8* eff);

void func_8009e160(s32 camId, u8* eff) {
    u8* w = *(u8**)(eff + 0xc);
    Mtx34 rotZ, mtx, rotY;
    PSMTXRotRad(rotY, 'y', 0.017453292f * -*(f32*)(camGetPtr(camId) + 0x180));

    u8* p = w;
    for (s32 i = 0; i < *(s32*)(w + 0x3d0); p += 0x20, i++) {
        if (*(u8*)(p + 0x3d4) != 0) {
            PSMTXTrans(mtx, *(f32*)(p + 0x3d8), *(f32*)(p + 0x3dc), *(f32*)(p + 0x3e0));
            PSMTXConcat(mtx, rotY, mtx);
            PSMTXRotRad(rotZ, 'z', 0.017453292f * *(f32*)(p + 0x3e4));
            PSMTXConcat(mtx, rotZ, mtx);
            func_8005f82c(*(s32*)(w + 0x3c8), mtx, (f32)(*(u8*)(p + 0x3d5) - 1));
        }
    }
    p = w;
    for (s32 i = 0; i < *(s32*)(w + 0xbdc); p += 0x20, i++) {
        if (*(u8*)(p + 0xbe0) != 0) {
            PSMTXTrans(mtx, *(f32*)(p + 0xbe4), *(f32*)(p + 0xbe8), *(f32*)(p + 0xbec));
            PSMTXConcat(mtx, rotY, mtx);
            PSMTXRotRad(rotZ, 'z', 0.017453292f * *(f32*)(p + 0xbf0));
            PSMTXConcat(mtx, rotZ, mtx);
            func_8005f82c(*(s32*)(w + 0xbd4), mtx, (f32)(*(u8*)(p + 0xbe1) - 1));
        }
    }
    p = w;
    for (s32 i = 0; i < *(s32*)(w + 0xfe8); p += 0x20, i++) {
        if (*(u8*)(p + 0xfec) != 0) {
            PSMTXTrans(mtx, *(f32*)(p + 0xff0), *(f32*)(p + 0xff4), *(f32*)(p + 0xff8));
            PSMTXConcat(mtx, rotY, mtx);
            PSMTXRotRad(rotZ, 'z', 0.017453292f * *(f32*)(p + 0xffc));
            PSMTXConcat(mtx, rotZ, mtx);
            func_8005f82c(*(s32*)(w + 0xfe0), mtx, (f32)(*(u8*)(p + 0xfed) - 1));
        }
    }
}
}
