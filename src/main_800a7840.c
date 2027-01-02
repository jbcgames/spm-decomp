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
s32 func_80061eb8(void*, s32, f32, f32, void*, void*, void*, void*, void*, void*, s32, void*, void*);
s32 func_800630b8(void*, s32, s32, Mtx34);
void func_800c7944(s32, f32, f32, f32, f32);
f32 dispCalcZ(void*);
s32 func_80063308(void*);
void dispEntry(s32, s32, f32, void*, void*);
void func_800a7ab8(s32, void*);

void func_800a7840(u8* eff);

void func_800a7840(u8* eff) {
    u8* w = *(u8**)(eff + 0xc);
    if (*(u16*)(eff + 0x0) & 4) {
        *(u16*)(eff + 0x0) &= ~4;
        effDelete(eff);
        return;
    }
    *(s32*)(w + 0xc8) += 1;
    f32 tmp1, tmp2, tmp3, tmp4;
    func_80061eb8(w + 0xd8, 0, 0.0f, 0.0f, w + 0x4, w + 0x8, w + 0xc, NULL, &tmp1, &tmp2, 0, &tmp3, &tmp4);

    if (*(s32*)(w + 0x0) == 1 && *(u8*)(w + 0x18) != 0 && ((*(u32*)(w + 0xc8)) & 3) == 1) {
        u8* sub = *(u8**)(w + 0x14);
        Mtx34 m0;
        if (func_800630b8(w + 0xd8, *(s32*)(sub + 0x0), *(s32*)(sub + 0x30), m0) != 0) {
            u8* s = *(u8**)(w + 0x14);
            Mtx34 m1, m2, m3;
            PSMTXTrans(m1, *(f32*)(s + 0x34), *(f32*)(s + 0x38), *(f32*)(s + 0x3c));
            if (*(f32*)(s + 0x48) != 0.0f) {
                PSMTXRotRad(m2, 'z', 0.017453292f * *(f32*)(s + 0x48));
                PSMTXConcat(m1, m2, m1);
            }
            if (*(f32*)(s + 0x44) != 0.0f) {
                PSMTXRotRad(m2, 'y', 0.017453292f * *(f32*)(s + 0x44));
                PSMTXConcat(m1, m2, m1);
            }
            if (*(f32*)(s + 0x40) != 0.0f) {
                PSMTXRotRad(m2, 'x', 0.017453292f * *(f32*)(s + 0x40));
                PSMTXConcat(m1, m2, m1);
            }
            PSMTXScale(m2, 0.5f * (0.5f * *(f32*)(s + 0x4c)), 0.5f * (0.5f * *(f32*)(s + 0x50)), 0.5f * (0.5f * *(f32*)(s + 0x54)));
            PSMTXConcat(m1, m2, m1);
            PSMTXConcat(m0, m1, m3);
            func_800c7944(0x19, m3[0][3], m3[1][3], m3[2][3], 1.0f);
        }
    }
    Vec pos;
    pos.x = *(f32*)(w + 0x4);
    pos.y = *(f32*)(w + 0x8);
    pos.z = *(f32*)(w + 0xc);
    Vec pos2 = pos;
    f32 z = dispCalcZ(&pos2);
    s32 cam = func_80063308(w + 0xd8);
    dispEntry(cam, 9, z, (void*)func_800a7ab8, eff);
}
}
