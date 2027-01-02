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

f64 sin(f64);

s32 func_8022bd68(u8* evt, s32 isFirstCall);

s32 func_8022bd68(u8* evt, s32 isFirstCall) {
    u8* npc = *(u8**)(evt + 0x168);
    if (isFirstCall != 0) {
        *(f32*)(evt + 0x88) = 4.0f;
        *(f32*)(evt + 0x84) = 0.0f;
        *(f32*)(evt + 0x74) = 80.0f;
        *(f32*)(evt + 0x7c) = 80.0f;
        *(f32*)(evt + 0x78) = 0.5f * (160.0f - *(f32*)(npc + 0x2a4));
    }
    if (*(f32*)(npc + 0x2a0) < -270.0f && *(f32*)(evt + 0x74) < 0.0f) {
        *(f32*)(evt + 0x74) *= -1.0f;
    }
    if (*(f32*)(npc + 0x2a0) > 270.0f && *(f32*)(evt + 0x74) > 0.0f) {
        *(f32*)(evt + 0x74) *= -1.0f;
    }
    if (*(f32*)(npc + 0x2a8) < -75.0f && *(f32*)(evt + 0x7c) < 0.0f) {
        *(f32*)(evt + 0x7c) *= -1.0f;
    }
    if (*(f32*)(npc + 0x2a8) > 75.0f && *(f32*)(evt + 0x7c) > 0.0f) {
        *(f32*)(evt + 0x7c) *= -1.0f;
    }

    f32 t = *(f32*)(evt + 0x84) + *(f32*)(npc + 0x444);
    *(f32*)(evt + 0x84) = t;
    f32 q1 = 0.25f * *(f32*)(evt + 0x88);
    if (t >= q1 && (t - *(f32*)(npc + 0x444)) < q1) {
        *(f32*)(evt + 0x78) = 0.5f * (*(f32*)(npc + 0x2a4) - 15.0f);
    } else {
        f32 q3 = 0.75f * *(f32*)(evt + 0x88);
        if (t >= q3 && (t - *(f32*)(npc + 0x444)) < q3) {
            *(f32*)(evt + 0x78) = 0.5f * (160.0f - *(f32*)(npc + 0x2a4));
        }
    }

    f32 prevSin = *(f32*)(evt + 0x78) * (f32)sin(0.017453292f * (360.0f * (*(f32*)(evt + 0x84) - *(f32*)(npc + 0x444)) / *(f32*)(evt + 0x88)));
    f32 curSin = *(f32*)(evt + 0x78) * (f32)sin(0.017453292f * (360.0f * *(f32*)(evt + 0x84) / *(f32*)(evt + 0x88)));
    *(f32*)(npc + 0x3f0) += *(f32*)(evt + 0x74) * *(f32*)(npc + 0x444);
    *(f32*)(npc + 0x3f4) += curSin - prevSin;
    *(f32*)(npc + 0x3f8) += *(f32*)(evt + 0x7c) * *(f32*)(npc + 0x444);

    if (*(f32*)(evt + 0x84) >= *(f32*)(evt + 0x88)) {
        *(f32*)(evt + 0x84) -= *(f32*)(evt + 0x88);
    }
    return 0;
}
}
