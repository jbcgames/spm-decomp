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

u8* marioGetPtr(void);
f32 angleABf(f32, f32, f32, f32);
f32 compAngle(f32, f32);
f64 sin(f64);
f64 cos(f64);
s32 func_801bcc8c(void*, void*);
s32 hitCheckVecFilter(void*, void*);
s32 rand(void);

s32 func_8022dda8(u8* evt, s32 isFirstCall);

s32 func_8022dda8(u8* evt, s32 isFirstCall) {
    u8* npc = *(u8**)(evt + 0x168);
    if ((*(u32*)(npc + 0x430) | *(u32*)(npc + 0x434)) == 0) {
        return 0;
    }
    if (isFirstCall != 0) {
        *(s32*)(npc + 0x42c) = 0;
        *(s32*)(npc + 0x428) = 0;
        *(s32*)(npc + 0x41c) = 0;
        *(s32*)(npc + 0x418) = 0;
        *(f32*)(npc + 0x420) = 0.0f;
        *(f32*)(npc + 0x494) = 0.0f;
        *(f32*)(npc + 0x3b8) = 30.0f;
    }
    u8* mario = marioGetPtr();
    f32 ang;
    if (*(s32*)(npc + 0x2ec) == 0) {
        if (*(f32*)(npc + 0x2a0) < *(f32*)(mario + 0x5c)) {
            ang = 90.0f;
        } else {
            ang = 270.0f;
        }
    } else {
        ang = angleABf(*(f32*)(npc + 0x2a0), *(f32*)(npc + 0x2a8), *(f32*)(mario + 0x5c), *(f32*)(mario + 0x64));
    }
    if (compAngle(ang, *(f32*)(npc + 0x3b4)) > 90.0f) {
        return 2;
    }
    *(f32*)(npc + 0x3b4) = ang;
    f32 rad = 0.017453292f * ang;
    f32 spd = *(f32*)(npc + 0x3b8) * *(f32*)(npc + 0x444);
    f32 dx = spd * (f32)sin(rad);
    f32 dz = spd * -(f32)cos(rad);

    Vec start;
    start.x = *(f32*)(npc + 0x2a0) + dx;
    start.y = *(f32*)(npc + 0x2a4) + 5.0f;
    start.z = *(f32*)(npc + 0x2a8) + dz;
    Vec dir = {0.0f, -1.0f, 0.0f};

    u8 hit[0x44];
    *(Vec*)(hit + 0xc) = start;
    *(Vec*)(hit + 0x18) = dir;
    *(f32*)(hit + 0x3c) = 7.0f;
    *(u8**)(hit + 0x40) = npc;

    if (hitCheckVecFilter(hit, (void*)func_801bcc8c) == 0) {
        *(s32*)(npc + 0x568) = 3;
        return isFirstCall != 0 ? 1 : 2;
    }
    *(s32*)(npc + 0x568) = 0;
    *(f32*)(npc + 0x3f0) += dx;
    *(f32*)(npc + 0x3f8) += dz;
    return ((f32)rand() / 32768.0f) / *(f32*)(npc + 0x444) < 0.5f;
}
}
