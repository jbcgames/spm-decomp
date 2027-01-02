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

extern char lbl_8032a7a8[];
void effDelete(void*);
void* effEntry(void);
void* __memAlloc(s32 heap, u32 size);
void func_800b3eec(void*);
s32 func_8005fc64(const char*, const char*);
s32 func_8005fe84(s32);
s32 func_80061eb8(void*, s32, f32, f32, void*, void*, void*, void*, void*, void*, s32, void*, void*);
f32 dispCalcZ(void*);
void dispEntry(s32, s32, f32, void*, void*);
void func_800b3d34(s32, void*);

void func_800b3a7c(u8* eff);

void func_800b3a7c(u8* eff) {
    u8* w = *(u8**)(eff + 0xc);
    if (*(u16*)(eff + 0x0) & 4) {
        *(u16*)(eff + 0x0) &= ~4;
        *(s32*)(w + 0x28) = 1;
    }
    switch (*(s32*)(w + 0x20)) {
        case 0:
            if (*(s32*)(w + 0x28) == 1) {
                *(s32*)(w + 0x20) = 1;
                *(u8*)(w + 0x2c) = 0;
                *(u8*)(w + 0x3c) = 0;
                *(u8*)(w + 0x4c) = 1;
                break;
            }
            if (*(s32*)(w + 0x28) == 2) {
                *(f32*)(w + 0x18) -= 0.016666668f;
                if (*(f32*)(w + 0x18) < 0.0f) {
                    effDelete(eff);
                    return;
                }
            }
            if (*(s32*)(w + 0x28) == 0 && ((*(u32*)(w + 0x24)) & 1) == 0) {
                f32 a3 = *(f32*)(w + 0x1c);
                f32 a2 = *(f32*)(w + 0x14);
                f32 a1 = *(f32*)(w + 0x10);
                f32 a0 = *(f32*)(w + 0xc);
                u8* subEff = (u8*)effEntry();
                *(const char**)(subEff + 0x14) = lbl_8032a7a8;
                u8* sw = (u8*)__memAlloc(4, 0x20);
                *(void**)(subEff + 0xc) = sw;
                *(void**)(subEff + 0x10) = (void*)func_800b3eec;
                *(u16*)(subEff + 0x0) |= 2;
                *(f32*)(sw + 0x0) = a0;
                *(f32*)(sw + 0x4) = a1;
                *(f32*)(sw + 0x8) = a2;
                *(f32*)(sw + 0xc) = 1.0f;
                *(f32*)(sw + 0x10) = a3;
                s32 h = func_8005fc64(lbl_8032a7a8 + 0x13, lbl_8032a7a8 + 0x21);
                *(s32*)(sw + 0x14) = h;
                *(s32*)(sw + 0x18) = func_8005fe84(h);
                *(s32*)(sw + 0x1c) = 0;
            }
            *(s32*)(w + 0x24) += 1;
            break;
        case 1:
            if (*(s32*)(w + 0x54) > *(s32*)(w + 0x58)) {
                effDelete(eff);
                return;
            }
            break;
    }

    if (*(s32*)(w + 0x34) > *(s32*)(w + 0x38)) {
        *(u8*)(w + 0x2c) = 0;
    }
    if (*(u8*)(w + 0x2c) != 0) {
        *(s32*)(w + 0x34) += 1;
    }
    if (*(u8*)(w + 0x3c) != 0) {
        *(s32*)(w + 0x44) += 1;
    }
    if (*(u8*)(w + 0x4c) != 0) {
        *(s32*)(w + 0x54) += 1;
    }

    f32 t1, t2, t3;
    func_80061eb8(w + 0x5c, 0, 0.0f, 0.5f, w + 0xc, w + 0x10, w + 0x14, NULL, &t1, &t2, 0, w + 0x1c, &t3);
    Vec pos;
    pos.x = *(f32*)(w + 0xc);
    pos.y = *(f32*)(w + 0x10);
    pos.z = *(f32*)(w + 0x14);
    Vec pos2 = pos;
    f32 z = dispCalcZ(&pos2);
    dispEntry(5, 0xa, z, (void*)func_800b3d34, eff);
}
}
