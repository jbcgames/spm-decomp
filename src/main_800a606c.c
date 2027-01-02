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
void sincosf(f32, f32*, f32*);
s32 func_80061eb8(void*, s32, f32, f32, void*, void*, void*, void*, void*, void*, s32, void*, void*);
f32 dispCalcZ(void*);
void dispEntry(s32, s32, f32, void*, void*);
void func_800a6314(s32, void*);

void func_800a606c(u8* eff);

void func_800a606c(u8* eff) {
    u8* w = *(u8**)(eff + 0xc);
    if (*(u16*)(eff + 0x0) & 4) {
        *(u16*)(eff + 0x0) &= ~4;
        effDelete(eff);
        return;
    }
    u8* p = w;
    for (s32 i = 0; i < 3; i++, p += 0x18) {
        if (*(u8*)(p + 0x24) == 0) {
            if (*(s32*)(w + 0x1c) < 0x1e) continue;
            *(s32*)(w + 0x1c) = 0;
            *(s32*)(p + 0x28) = 1;
            *(u8*)(p + 0x24) = 1;
        }
        if (*(s32*)(p + 0x28) > *(s32*)(w + 0x20)) {
            *(u8*)(p + 0x24) = 0;
            continue;
        }
        if (*(s32*)(p + 0x28) >= 0) {
            *(f32*)(p + 0x2c) += *(f32*)(p + 0x34);
            *(f32*)(p + 0x30) += *(f32*)(p + 0x38);
        }
        *(s32*)(p + 0x28) += 1;
    }
    *(s32*)(w + 0x1c) += 1;

    p = w;
    for (s32 i = 0; i < 6; i++, p += 0x18) {
        if (*(u8*)(p + 0x78) == 0) {
            if (*(s32*)(w + 0x70) < 0x14) continue;
            *(s32*)(w + 0x70) = 0;
            f32 s, c;
            sincosf(frand(360.0f), &s, &c);
            *(s32*)(p + 0x7c) = 0;
            *(f32*)(p + 0x80) = 0.0f;
            *(f32*)(p + 0x84) = 0.0f;
            *(f32*)(p + 0x88) = s;
            *(f32*)(p + 0x8c) = c;
            *(u8*)(p + 0x78) = 1;
        }
        if (*(s32*)(p + 0x7c) > *(s32*)(w + 0x74)) {
            *(u8*)(p + 0x78) = 0;
            continue;
        }
        if (*(s32*)(p + 0x7c) >= 0) {
            *(f32*)(p + 0x80) += *(f32*)(p + 0x88);
            *(f32*)(p + 0x84) += *(f32*)(p + 0x8c);
        }
        *(s32*)(p + 0x7c) += 1;
    }
    *(s32*)(w + 0x70) += 1;

    if (*(s32*)(w + 0x118) == 0) {
        if (*(s32*)(w + 0x114) > *(s32*)(w + 0x110)) {
            *(s32*)(w + 0x118) += 1;
            *(s32*)(w + 0x114) = 0;
        }
    }
    *(s32*)(w + 0x114) += 1;
    *(f32*)(w + 0x14) += 0.01f;
    if (*(f32*)(w + 0x14) > 1.0f) {
        *(f32*)(w + 0x14) = 1.0f;
    }

    f32 t1, t2, t3, t4;
    func_80061eb8(w + 0x11c, 1, 0.0f, 0.0f, w + 0x4, w + 0x8, w + 0xc, NULL, &t1, &t2, 0, &t3, &t4);
    Vec pos;
    pos.x = *(f32*)(w + 0x4);
    pos.y = *(f32*)(w + 0x8);
    pos.z = *(f32*)(w + 0xc);
    Vec pos2 = pos;
    f32 z = dispCalcZ(&pos2);
    dispEntry(5, 0xd, z, (void*)func_800a6314, eff);
}
}
