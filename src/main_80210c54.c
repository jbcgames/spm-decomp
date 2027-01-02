#include <common.h>

extern "C" {

typedef struct { u8 r, g, b, a; } GXColor;
typedef struct { f32 x, y, z; } Vec;
typedef f32 Mtx34[3][4];
typedef Mtx34 Mtx;

void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z);
void PSMTXScale(Mtx m, f32 x, f32 y, f32 z);
void PSMTXRotRad(Mtx m, char axis, f32 rad);
void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);


u8* npcGetPartById(u8* npc, s32 id);
f64 sin(f64 x);

s32 func_80210c54(u8* evt, s32 isFirstCall);
s32 func_80210c54(u8* evt, s32 isFirstCall) {
    u8* npc = *(u8**)(evt + 0x168);
    u8* part = npcGetPartById(npc, 2);
    f32 px = 0.0010000000474974513f * (f32)*(s32*)(part + 0x2b8);
    f32 py = 0.0010000000474974513f * (f32)*(s32*)(part + 0x2c4);
    if (isFirstCall != 0) {
        f32 t = 0.75f * px;
        *(f32*)(part + 0x2bc) = t;
        *(f32*)(part + 0x2c8) = py - t;
        *(f32*)(part + 0x2c0) = 40.0f;
        *(f32*)(part + 0x2cc) = 80.0f;
    }
    if (*(s32*)(part + 0x2b4) == 0) {
        return 0;
    }
    if (*(f32*)(npc + 0x444) <= 0.0f) {
        return 0;
    }
    f32 prevX = *(f32*)(part + 0x2bc);
    *(f32*)(part + 0x2bc) = prevX + *(f32*)(npc + 0x444);
    if (*(f32*)(part + 0x2bc) >= px) {
        *(f32*)(part + 0x2bc) -= px;
    }
    f32 prevY = *(f32*)(part + 0x2c8);
    *(f32*)(part + 0x2c8) = prevY + *(f32*)(npc + 0x444);
    if (*(f32*)(part + 0x2c8) >= py) {
        *(f32*)(part + 0x2c8) -= py;
    }
    f32 s0 = (f32)sin(0.01745329238474369f * ((360.0f * prevX) / px));
    f32 s1 = (f32)sin(0.01745329238474369f * ((360.0f * *(f32*)(part + 0x2bc)) / px));
    f32 dx = *(f32*)(part + 0x2c0) * s1 - *(f32*)(part + 0x2c0) * s0;
    f32 sy0 = (f32)sin(0.01745329238474369f * ((360.0f * prevY) / py));
    f32 sy1 = (f32)sin(0.01745329238474369f * ((360.0f * *(f32*)(part + 0x2c8)) / py));
    f32 dy = *(f32*)(part + 0x2cc) * sy1 - *(f32*)(part + 0x2cc) * sy0;
    if (dx > 0.0f) {
        if (*(f32*)(npc + 0x2a0) >= 230.0f) {
            dx = 0.0f;
        }
    } else if (dx < 0.0f) {
        if (*(f32*)(npc + 0x2a0) <= -230.0f) {
            dx = 0.0f;
        }
    }
    if (dy > 0.0f) {
        if (*(f32*)(npc + 0x2a4) >= 280.0f) {
            dy = 0.0f;
        }
    } else if (dy < 0.0f) {
        if (*(f32*)(npc + 0x2a4) <= -70.0f) {
            dy = 0.0f;
        }
    }
    *(f32*)(npc + 0x3f0) += dx;
    *(f32*)(npc + 0x3f4) += dy;
    return 0;
}

}
