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

extern u8 lbl_804e2c28[];
u8* marioGetPtr(void);
f32 func_801c38a4(u8*);
f32 marioGetHitboxWidthRaw(void);
f32 frand(f32);
f32 angleABf(f32, f32, f32, f32);
f32 distABf(f32, f32, f32, f32);
f32 func_801317e0(void);
f32 func_801318f8(void);
void func_801ca1a4(u8*, void*);
s32 npcSetAnim(u8*, s32, s32);
void func_801c24cc(u8*, s32);
f64 cos(f64);
f64 sin(f64);

s32 func_80235dec(u8* evt, s32 isFirstCall);

s32 func_80235dec(u8* evt, s32 isFirstCall) {
    u8* npc = *(u8**)(evt + 0x168);
    if ((*(u32*)(npc + 0x430) | *(u32*)(npc + 0x434)) == 0) {
        return 0;
    }
    if (isFirstCall != 0) {
        *(s32*)(npc + 0x568) = 0;
        *(s32*)(npc + 0x42c) = 0;
        *(s32*)(npc + 0x428) = 0;
        *(s32*)(npc + 0x41c) = 0;
        *(s32*)(npc + 0x418) = 0;
        *(f32*)(npc + 0x494) = 0.0f;
        *(f32*)(npc + 0x3b8) = 54.0f;
    }
    u8* mario = marioGetPtr();
    s32 side;
    if (*(f32*)(npc + 0x2a0) < *(f32*)(mario + 0x5c)) {
        *(f32*)(npc + 0x3b4) = 90.0f;
        *(s32*)(npc + 0x508) = 1;
        side = -1;
    } else {
        *(f32*)(npc + 0x3b4) = 270.0f;
        *(s32*)(npc + 0x508) = -1;
        side = 1;
    }
    Vec target;
    target.x = *(f32*)(mario + 0x5c);
    target.y = *(f32*)(mario + 0x60);
    target.z = *(f32*)(mario + 0x64);
    f32 rad = 0.75f * func_801c38a4(npc) + 0.5f * marioGetHitboxWidthRaw();
    target.x += (f32)side * (frand(5.0f) + rad - 2.5f);
    target.y += 10.0f + frand(5.0f) - 2.5f;

    f32 ang = 0.017453292f * angleABf(*(f32*)(npc + 0x2a0), *(f32*)(npc + 0x2a4), target.x, target.y);
    if (distABf(*(f32*)(npc + 0x2a0), *(f32*)(npc + 0x2a4), target.x, target.y) < 5.0f) {
        f32 dx = (f32)side * (*(f32*)(npc + 0x2a0) - *(f32*)(mario + 0x5c));
        (void)(*(f32*)(npc + 0x2a4) < *(f32*)(mario + 0x60));
        f32 h = 0.5f * (*(f32*)(lbl_804e2c28 + 0x1c) + func_801317e0());
        if (h <= dx || func_801318f8() <= dx) {
            func_801ca1a4(npc, npc + 0x44);
            if (npcSetAnim(npc, 0x19, 0) != 0) {
                func_801c24cc(npc, 1);
            }
            return 2;
        }
    }
    f32 spd = *(f32*)(npc + 0x3b8) * *(f32*)(npc + 0x444);
    *(f32*)(npc + 0x3f4) += spd * -(f32)cos(ang);
    *(f32*)(npc + 0x3f0) += spd * (f32)sin(ang);
    return 0;
}
}
