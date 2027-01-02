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

u8* npcGetPartById(u8*, s32);

s32 func_8022eef8(u8* evt, s32 isFirstCall);

s32 func_8022eef8(u8* evt, s32 isFirstCall) {
    u8* npc = *(u8**)(evt + 0x168);
    u8* p7 = npcGetPartById(npc, 7);
    f32 scale = 1.0f;
    if (p7 == NULL) {
        return 2;
    }
    u8* p1 = npcGetPartById(npc, 1);
    u8* p11 = npcGetPartById(npc, 0xb);
    *(u32*)(p11 + 0x2c) |= 6;
    if (*(u32*)(p1 + 0x30) & 4) {
        *(u32*)(p11 + 0x30) |= 4;
    }
    *(u32*)(p11 + 0x4c) = *(u32*)(p1 + 0x4c);
    if (isFirstCall != 0) {
        *(f32*)(evt + 0x74) = 0.0f;
    }
    if (*(f32*)(npc + 0x444) > 0.0f) {
        *(f32*)(evt + 0x74) += *(f32*)(npc + 0x444);
    }
    f32 t = *(f32*)(evt + 0x74);
    if (t < 0.28333333f) {
        *(f32*)(p7 + 0x20) = 10.0f;
        *(f32*)(p7 + 0x24) = 10.0f;
        *(f32*)(p7 + 0x3c) = 10.0f;
        *(f32*)(p7 + 0x40) = 10.0f;
        *(u16*)(p7 + 0x2) = 2;
        return 0;
    } else if (t < 0.53333336f) {
        *(f32*)(p7 + 0x20) = -17.0f * scale;
        *(f32*)(p7 + 0x24) = 15.5f * scale;
        *(f32*)(p7 + 0x3c) = 37.0f * scale;
        *(f32*)(p7 + 0x40) = 35.5f * scale;
        *(u16*)(p7 + 0x2) = 2;
        return 0;
    } else if (t < 0.6f) {
        *(f32*)(p7 + 0x20) = 3.75f * scale;
        *(f32*)(p7 + 0x24) = 15.5f * scale;
        *(f32*)(p7 + 0x3c) = 78.5f * scale;
        *(f32*)(p7 + 0x40) = 49.5f * scale;
        *(u16*)(p7 + 0x2) = 2;
        return 0;
    } else if (t < 0.65f) {
        *(f32*)(p7 + 0x20) = 57.0f * scale;
        *(f32*)(p7 + 0x24) = -3.0f * scale;
        *(f32*)(p7 + 0x3c) = 0.9f * (96.0f * scale);
        *(f32*)(p7 + 0x40) = 0.75f * (68.0f * scale);
        *(u16*)(p7 + 0x2) = 2;
        return 0;
    } else if (t < 1.65f) {
        *(u32*)(p11 + 0x2c) &= ~6u;
        *(f32*)(p7 + 0x20) = 52.5f * scale;
        *(f32*)(p7 + 0x24) = -3.0f * scale;
        *(f32*)(p7 + 0x3c) = 0.9f * (105.0f * scale);
        *(f32*)(p7 + 0x40) = 0.75f * (23.0f * scale);
        *(u16*)(p7 + 0x2) = 0;
        return 0;
    } else {
        *(f32*)(p7 + 0x20) = 15.0f;
        *(f32*)(p7 + 0x24) = 10.0f;
        *(f32*)(p7 + 0x3c) = 18.0f;
        *(f32*)(p7 + 0x40) = 20.0f;
        *(u16*)(p7 + 0x2) = 0;
        return 2;
    }
}
}
