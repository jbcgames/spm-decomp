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


u8* marioGetPtr(void);
void evtSetValue(void* evt, s32 var, s32 val);
s32 marioCheck3d(void);
s32 func_8014abf8(void);
f32 func_80126e6c(void);
f32 compAngle(f32 a, f32 b);
f32 func_801c38b4(u8* npc);
f32 func_801c38a4(u8* npc);
f32 func_801c38c4(u8* npc);

s32 func_8020198c(u8* evt);
s32 func_8020198c(u8* evt) {
    s32* args = *(s32**)(evt + 0x14);
    u8* npc = *(u8**)(evt + 0x168);
    s32 outVar = args[0];
    u8* mario = marioGetPtr();
    evtSetValue(evt, outVar, 0);
    if (*(s32*)(npc + 0x2ec) == 0 && marioCheck3d() != 0) {
        return 2;
    }
    if (*(s32*)(npc + 0x2ec) == 1 && marioCheck3d() == 0) {
        return 2;
    }
    if (func_8014abf8() == 0) {
        return 2;
    }
    Vec mpos;
    mpos.x = *(f32*)(mario + 0x5c);
    mpos.y = *(f32*)(mario + 0x60);
    mpos.z = *(f32*)(mario + 0x64);
    s32 dir = (compAngle(func_80126e6c(), 0.0f) < 90.0f) ? -1 : 1;
    f32 rx = 110.0f;
    f32 rz = 40.0f;
    if (marioCheck3d() == 0) {
        mpos.x += 70.0f * (f32)dir;
    } else {
        mpos.z += 70.0f * (f32)dir;
    }
    evtSetValue(evt, outVar, 2);
    if (*(f32*)(npc + 0x2a4) - 10.0f <= mpos.y + 50.0f &&
        *(f32*)(npc + 0x2a4) + func_801c38b4(npc) >= mpos.y - 10.0f) {
        if (*(s32*)(npc + 0x2ec) == 0) {
            if (*(f32*)(npc + 0x2a0) - 0.5f * func_801c38a4(npc) <= mpos.x + rx &&
                *(f32*)(npc + 0x2a0) + 0.5f * func_801c38a4(npc) >= mpos.x - rx) {
                evtSetValue(evt, outVar, 1);
            }
        } else {
            if (*(f32*)(npc + 0x2a8) - 0.5f * func_801c38a4(npc) <= mpos.z + rx &&
                *(f32*)(npc + 0x2a8) + 0.5f * func_801c38a4(npc) >= mpos.z - rx &&
                *(f32*)(npc + 0x2a0) - 0.5f * func_801c38c4(npc) <= mpos.z + rz &&
                *(f32*)(npc + 0x2a0) + 0.5f * func_801c38c4(npc) >= mpos.z - rz) {
                evtSetValue(evt, outVar, 1);
            }
        }
    }
    return 2;
}

}
