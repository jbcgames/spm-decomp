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
s32 marioKeyOffChk(void);
s32 marioCtrlOffChk(void);
u8* marioGetPtr(void);
u8* camGetPtr(s32);
f32 frand(f32);
s32 func_80061eb8(void*, s32, f32, f32, void*, void*, void*, void*, void*, void*, s32, void*, void*);
void func_800a3548(void*, f32, f32, s32);
f32 dispCalcZ(void*);
void dispEntry(s32, s32, f32, void*, void*);
void func_800a8610(s32, void*);

void func_800a83bc(u8* eff);

void func_800a83bc(u8* eff) {
    u8* w = *(u8**)(eff + 0xc);
    if (*(u16*)(eff + 0x0) & 4) {
        *(u16*)(eff + 0x0) &= ~4;
        effDelete(eff);
        return;
    }
    if (*(s16*)(w + 0x1c) == 0 && *(s16*)(w + 0x1e) == 0) {
        if (marioKeyOffChk() != 0) return;
        if (marioCtrlOffChk() != 0) return;
        if (*(u16*)(marioGetPtr() + 0x2c) == 0x19) return;
    }
    if (*(s32*)(w + 0x0) == 2) {
        u8* npc = *(u8**)(w + 0x8);
        if (npc != NULL && *(s32*)(npc + 0x2ec) == 1 && *(s32*)(camGetPtr(5) + 0x158) == 1) {
            if ((*(u32*)(*(u8**)(w + 0x8) + 0x654) & 1) == 0) {
                return;
            }
        }
    }
    f32 rx = frand(0.5f) - 0.25f;
    f32 ry = 0.25f + frand(0.5f);
    f32 outX, outY, outZ, outW, outH, tmp1, tmp2;
    if (func_80061eb8(w, 1, rx, ry, &outX, &outY, &outZ, NULL, &outW, &outH, 0, &tmp1, &tmp2) != 0) {
        if (*(s32*)(w + 0x30) > 0) {
            *(s32*)(w + 0x30) -= 1;
        } else {
            func_800a3548(w, rx, ry, -1);
            *(s32*)(w + 0x34) += 1;
            if (*(s32*)(w + 0x34) >= 5) {
                *(s32*)(w + 0x34) = 0;
            }
            *(s32*)(w + 0x30) = 0x12;
        }
        if (*(s16*)(w + 0x1c) != 1) {
            func_80061eb8(w, 1, 0.0f, 0.5f, w + 0x38, w + 0x3c, w + 0x40, w + 0x44, &outW, &outH, 0, &tmp1, w + 0x2c);
            *(f32*)(w + 0x28) = (outW > outH) ? outW : outH;
            *(s32*)(w + 0x24) += 1;
            f32 z = dispCalcZ(w + 0x38);
            dispEntry(5, 0xd, z, (void*)func_800a8610, eff);
        }
    }
}
}
