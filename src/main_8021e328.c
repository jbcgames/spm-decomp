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
s32 evtGetValue(u8*, s32);
s32 irand(s32);
f32 angleABf(f32, f32, f32, f32);
f64 sin(f64);
f64 cos(f64);
void evtSetValue(u8*, s32, s32);
void evtSetFloat(u8*, s32, f32);

s32 func_8021e328(u8* evt, s32 isFirstCall);

s32 func_8021e328(u8* evt, s32 isFirstCall) {
    (void)isFirstCall;
    s32* args = *(s32**)(evt + 0x14);
    u8* npc = *(u8**)(evt + 0x168);
    u8* mario = marioGetPtr();
    f32 speed = 100.0f;
    s32 flag = evtGetValue(evt, args[0]);
    s32 mode;
    if (*(s32*)(npc + 0x520) != 0) {
        mode = irand(2);
    } else {
        mode = 0;
    }
    if (flag != 0) {
        mode = 0;
    }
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
    f32 ang = angleABf(npos.x, npos.z, mpos.x, mpos.z);
    if (mode == 0) {
        ang = (f32)*(s32*)(npc + 0x538);
    }
    f32 dist = (f32)(irand(200) + 100);
    Vec base = *(Vec*)(npc + 0x2a0);
    f32 tx = base.x + dist * (f32)sin(0.017453292f * ang);
    f32 ty = base.y;
    f32 tz = base.z + dist * -(f32)cos(0.017453292f * ang);

    switch (*(s32*)(npc + 0x49c)) {
        case 0xd3:
            speed = 100.0f;
            break;
        case 0xd6:
            speed = 125.0f;
            break;
        case 0xd9:
            speed = 150.0f;
            break;
        case 0xdc:
            speed = 150.0f;
            break;
    }
    evtSetValue(evt, args[1], (s32)tx);
    evtSetValue(evt, args[2], (s32)ty);
    evtSetValue(evt, args[3], (s32)tz);
    evtSetFloat(evt, args[4], speed);
    return 2;
}
}
