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
u8* fairyIdToPtr(s32);
f32 func_801c38b4(u8*);
f64 fabs(f64);
void dispEntry(s32, s32, f32, void*, void*);
void func_801e7764(s32, void*);

void func_801e74b4(u8* npc);

void func_801e74b4(u8* npc) {
    u8* part = npcGetPartById(npc, 3);
    f32 maxStep = 200.0f * *(f32*)(npc + 0x444);
    u8* fairy = fairyIdToPtr(0);
    Vec target;
    if (*(s32*)(part + 0x2ac) == 0) {
        target = *(Vec*)(fairy + 0x48);
        f32 t = 0.5f;
        f32 inv = 1.0f - t;
        target.x = *(f32*)(part + 0x8) * t + *(f32*)(fairy + 0x48) * inv;
        target.y = *(f32*)(part + 0xc) * t + *(f32*)(fairy + 0x4c) * inv;
        target.z = *(f32*)(part + 0x10) * t + *(f32*)(fairy + 0x50) * inv;
    } else {
        target = *(Vec*)(npc + 0x2a0);
        target.y += 5.0f + func_801c38b4(npc);
        target.x += 15.0f * (f32)*(s32*)(npc + 0x508);
    }
    Vec diff;
    PSVECSubtract(&target, (Vec*)(part + 0x8), &diff);
    if ((f32)fabs(diff.x) > maxStep) diff.x = diff.x * maxStep / (f32)fabs(diff.x);
    if ((f32)fabs(diff.y) > maxStep) diff.y = diff.y * maxStep / (f32)fabs(diff.y);
    if ((f32)fabs(diff.z) > maxStep) diff.z = diff.z * maxStep / (f32)fabs(diff.z);
    *(f32*)(part + 0x8) += diff.x;
    *(f32*)(part + 0xc) += diff.y;
    *(f32*)(part + 0x10) += diff.z;

    if (*(s32*)(part + 0x2ac) == 1) {
        *(Vec*)(fairy + 0x48) = *(Vec*)(part + 0x8);
    }
    switch (*(s32*)(part + 0x2b0)) {
        case 0:
            break;
        case 1:
            *(s32*)(part + 0x2b0) = 2;
            *(f32*)(part + 0x2b4) = 0.0f;
            *(f32*)(part + 0x2b8) = 0.5f;
            *(Vec*)(part + 0x8) = *(Vec*)(fairy + 0x48);
        case 2:
            *(f32*)(part + 0x2b4) += *(f32*)(npc + 0x444);
            if (*(f32*)(part + 0x2b4) >= *(f32*)(part + 0x2b8)) {
                *(f32*)(part + 0x2b4) = *(f32*)(part + 0x2b8);
                *(s32*)(part + 0x2b0) = 3;
            }
        case 3:
            dispEntry(5, 0xa, 0.0f, (void*)func_801e7764, npc);
            break;
    }
}
}
