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
s32 irand(s32);
f64 fabs(f64);
f32 distABf(f32, f32, f32, f32);
void evtSetFloat(u8*, s32, f32);

s32 func_801e59c4(u8* evt, s32 isFirstCall);

s32 func_801e59c4(u8* evt, s32 isFirstCall) {
    (void)isFirstCall;
    s32* args = *(s32**)(evt + 0x14);
    s32 a0 = args[0];
    s32 a1 = args[1];
    s32 a2 = args[2];
    u8* mario = marioGetPtr();
    Vec pos;
    pos.x = *(f32*)(mario + 0x5c);
    pos.y = *(f32*)(mario + 0x60);
    pos.z = *(f32*)(mario + 0x64);
    u8* npc = *(u8**)(evt + 0x168);

    while (1) {
        pos.x = *(f32*)(mario + 0x5c) + (f32)irand(400) - 200.0f;
        if (pos.x <= -350.0f || pos.x >= 350.0f) {
            continue;
        }
        if (irand(100) < 0x43) {
            pos.y = 20.0f + 10.0f * (f32)irand(4);
        } else {
            pos.y = 40.0f + 32.0f * (f32)irand(3);
        }
        if (*(s32*)(npc + 0x2ec) == 0) {
            if ((f32)fabs(pos.x - *(f32*)(mario + 0x5c)) <= 100.0f && pos.y <= 80.0f) {
                continue;
            }
        } else {
            if (distABf(pos.x, pos.z, *(f32*)(mario + 0x5c), *(f32*)(mario + 0x64)) <= 120.0f && pos.y <= 80.0f) {
                continue;
            }
        }
        break;
    }

    evtSetFloat(evt, a0, pos.x);
    evtSetFloat(evt, a1, pos.y);
    evtSetFloat(evt, a2, pos.z);
    return 2;
}
}
