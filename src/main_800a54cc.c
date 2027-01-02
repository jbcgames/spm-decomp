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

void func_800a54cc(s32 camId, u8* eff);

void func_800a54cc(s32 camId, u8* eff) {
    u8* w = *(u8**)(eff + 0xc);
    Mtx34 base, tmp, draw, rot;
    PSMTXTrans(base, *(f32*)(w + 0x4), *(f32*)(w + 0x8), *(f32*)(w + 0xc));
    if (*(s16*)(w + 0x16) != 0) {
        PSMTXRotRad(rot, 'y', 0.017453292f * -*(f32*)(camGetPtr(camId) + 0x180));
        PSMTXConcat(base, rot, base);
    }
    PSMTXScale(tmp, *(f32*)(w + 0x10), *(f32*)(w + 0x10), 1.0f);
    PSMTXConcat(base, tmp, base);

    if (*(s32*)(w + 0x0) != 0) {
        u8* p = w;
        for (s32 i = 0; i < 3; i++, p += 0x1c) {
            if (*(s16*)(p + 0x28) != 0) {
                PSMTXTrans(tmp, 0.0f, *(f32*)(p + 0x2c), 0.0f);
                PSMTXConcat(base, tmp, draw);
                PSMTXScale(tmp, *(f32*)(p + 0x34), *(f32*)(p + 0x34), 1.0f);
                PSMTXConcat(draw, tmp, draw);
                PSMTXRotRad(tmp, 'z', 0.017453292f * *(f32*)(p + 0x3c));
                PSMTXConcat(draw, tmp, draw);
                func_8005f82c(*(s32*)(w + 0x24), draw, 0.0f);
            }
        }
    }
    u8* p = w;
    for (s32 i = 0; i < 3; i++, p += 0x1c) {
        if (*(s16*)(p + 0x28) != 0) {
            PSMTXTrans(tmp, 0.0f, *(f32*)(p + 0x2c), 0.0f);
            PSMTXConcat(base, tmp, draw);
            PSMTXScale(tmp, *(f32*)(p + 0x34), *(f32*)(p + 0x34), 1.0f);
            PSMTXConcat(draw, tmp, draw);
            PSMTXRotRad(tmp, 'z', 0.017453292f * *(f32*)(p + 0x3c));
            PSMTXConcat(draw, tmp, draw);
            func_8005f82c(*(s32*)(w + 0x20), draw, 0.0f);
        }
    }
    PSMTXTrans(tmp, 0.0f, *(f32*)(w + 0x84), 0.0f);
    PSMTXConcat(base, tmp, draw);
    PSMTXScale(tmp, *(f32*)(w + 0x88), *(f32*)(w + 0x88), 1.0f);
    PSMTXConcat(draw, tmp, draw);
    func_8005f82c(*(s32*)(w + 0x7c), draw, 0.0f);
}
}
