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
f32 distABf(f32, f32, f32, f32);
f32 angleABf(f32, f32, f32, f32);
void evtSetValue(u8*, s32, s32);

s32 func_80234078(u8* evt, s32 isFirstCall);

s32 func_80234078(u8* evt, s32 isFirstCall) {
    (void)isFirstCall;
    s32* args = *(s32**)(evt + 0x14);
    u8* npc = *(u8**)(evt + 0x168);
    u8* mario = marioGetPtr();

    Vec mpos, npos;
    mpos.x = *(f32*)(mario + 0x5c);
    mpos.y = *(f32*)(mario + 0x60);
    mpos.z = *(f32*)(mario + 0x64);
    npos.x = *(f32*)(npc + 0x2a0);
    npos.y = *(f32*)(npc + 0x2a4);
    npos.z = *(f32*)(npc + 0x2a8);
    if (*(s32*)(npc + 0x2ec) == 0) {
        mpos.z = npos.z;
    }

    f32 dist = distABf(npos.x, npos.z, mpos.x, mpos.z);
    if (*(s32*)(npc + 0x510) != 2) {
        dist = 0.0f;
    }

    f32 tx = *(f32*)(npc + 0x2a0);
    f32 ty = *(f32*)(npc + 0x2a4);
    f32 tz = *(f32*)(npc + 0x2a8);
    s32 close = 0;
    if (dist < 80.0f) {
        close = 1;
    }

    if (*(s32*)(npc + 0x2ec) == 0) {
        if (*(f32*)(npc + 0x2a0) >= *(f32*)(mario + 0x5c)) {
            *(s32*)(npc + 0x508) = -1;
            tx = *(f32*)(mario + 0x5c) + 80.0f;
        } else {
            *(s32*)(npc + 0x508) = 1;
            tx = *(f32*)(mario + 0x5c) - 80.0f;
        }
    } else {
        if (*(f32*)(npc + 0x2a8) >= *(f32*)(mario + 0x64)) {
            *(s32*)(npc + 0x508) = -1;
            tz = *(f32*)(mario + 0x64) + 80.0f;
            if (*(f32*)(npc + 0x2a8) < tz) {
                close = 1;
            }
        } else {
            *(s32*)(npc + 0x508) = 1;
            tz = *(f32*)(mario + 0x64) - 80.0f;
            if (*(f32*)(npc + 0x2a8) > tz) {
                close = 1;
            }
        }
    }

    if (close != 0) {
        tx = *(f32*)(npc + 0x2a0);
        tz = *(f32*)(npc + 0x2a8);
    }

    f32 ang;
    if (*(s32*)(npc + 0x2ec) == 0) {
        ang = angleABf(tx, 0.0f, mpos.x, 0.0f);
    } else {
        ang = angleABf(tx, tz + (f32)(*(s32*)(npc + 0x508) * 0x14), mpos.x, mpos.z);
    }
    *(s32*)(npc + 0x548) = (s32)ang;
    evtSetValue(evt, args[0], (s32)tx);
    evtSetValue(evt, args[1], (s32)ty);
    evtSetValue(evt, args[2], (s32)tz);
    evtSetValue(evt, args[3], close);
    return 2;
}
}
