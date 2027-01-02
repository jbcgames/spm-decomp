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

extern char lbl_80340400[];
s32 evtGetValue(u8*, s32);
u8* marioGetPtr(void);
void evtSetValue(u8*, s32, s32);
u8* evtNpcNameToPtr_NoAssert(u8*, s32);
f32 func_801c38a4(u8*);
f64 fabs(f64);
void func_801c8d48(u8*);
void spsndSFXOn_3D(const char*, void*);

s32 func_80205a58(u8* evt, s32 isFirstCall);

s32 func_80205a58(u8* evt, s32 isFirstCall) {
    (void)isFirstCall;
    s32* args = *(s32**)(evt + 0x14);
    u8* npc = *(u8**)(evt + 0x168);
    s32 name = evtGetValue(evt, args[0]);
    s32 type = evtGetValue(evt, args[1]);
    s32 outVar = args[2];
    u8* mario = marioGetPtr();
    evtSetValue(evt, outVar, 0);
    if (name == 0) return 2;
    u8* target = evtNpcNameToPtr_NoAssert(evt, name);
    if (target == NULL) return 2;
    if ((*(u32*)(target + 0x8) & ~1u) != 0) return 2;
    s32 st = *(s32*)(target + 0x2f8);
    if (st != 1 && st != 2) return 2;
    if (*(s32*)(mario + 0x3a8) == 1 && *(u8**)(mario + 0x3a4) == target) return 2;
    if (st == 5) return 2;
    if (*(f32*)(npc + 0x2a4) > 50.0f + *(f32*)(target + 0x2a4)) return 2;
    if (*(f32*)(npc + 0x2a4) < *(f32*)(target + 0x2a4) - 25.0f) return 2;
    f32 w1 = func_801c38a4(target);
    f32 w2 = func_801c38a4(npc);
    if ((f32)fabs(*(f32*)(npc + 0x2a0) - *(f32*)(target + 0x2a0)) > 0.5f * (w2 + w1) + 20.0f) return 2;

    *(s32*)(target + 0x304) = 2;
    *(s32*)(target + 0x30c) = 2;
    *(u8**)(target + 0x310) = npc;
    *(u32*)(target + 0x398) |= 0x20;
    *(s32*)(target + 0x300) = 4;
    *(s32*)(target + 0x314) = type;
    *(s32*)(target + 0x2f8) = 3;

    switch (type) {
        case 3:
            *(f32*)(target + 0x3bc) = 300.0f;
            *(s32*)(target + 0x42c) = 0;
            *(s32*)(target + 0x428) = 0;
            *(s32*)(target + 0x41c) = 0;
            *(s32*)(target + 0x418) = 0;
            *(s32*)(target + 0x338) = -1;
            *(s32*)(target + 0x33c) = -1;
            func_801c8d48(target);
            break;
        case 2:
            *(f32*)(target + 0x3bc) = 500.0f;
            *(s32*)(target + 0x42c) = 0;
            *(s32*)(target + 0x428) = 0;
            *(s32*)(target + 0x41c) = 0;
            *(s32*)(target + 0x418) = 0;
            *(s32*)(target + 0x338) = -1;
            *(s32*)(target + 0x33c) = -1;
            func_801c8d48(target);
            break;
        case 1:
            *(s32*)(target + 0x42c) = 0;
            *(s32*)(target + 0x428) = 0;
            *(s32*)(target + 0x41c) = 0;
            *(s32*)(target + 0x418) = 0;
            *(s32*)(target + 0x338) = -1;
            *(s32*)(target + 0x33c) = -1;
            func_801c8d48(target);
            break;
        case 5:
            spsndSFXOn_3D(lbl_80340400, target + 0x2a0);
            *(f32*)(target + 0x3bc) = 0.0f;
            break;
    }
    evtSetValue(evt, outVar, 1);
    return 2;
}
}
