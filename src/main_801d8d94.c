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
f64 sin(f64);
f64 cos(f64);
void* memset(void*, s32, u32);
u8* npcEntryFromSetupEnemy(s32, Vec*, s32, void*);
s32 evtCheckID(s32);
void* npcGetScript(u8*, s32);
u8* evtEntry(void*, s32, s32);

s32 func_801d8d94(u8* evt, s32 isFirstCall);

s32 func_801d8d94(u8* evt, s32 isFirstCall) {
    u8* npc = *(u8**)(evt + 0x168);
    marioGetPtr();
    if (isFirstCall != 0) {
        Vec pos;
        pos.x = *(f32*)(npc + 0x2a0);
        pos.y = *(f32*)(npc + 0x2a4) + 28.0f;
        pos.z = *(f32*)(npc + 0x2a8);
        f32 s1 = (f32)sin(0.017453292f * *(f32*)(npc + 0x534));
        pos.x += 24.0f * (f32)sin(0.017453292f * *(f32*)(npc + 0x530)) * s1;
        f32 c1 = (f32)cos(0.017453292f * *(f32*)(npc + 0x534));
        pos.z += 24.0f * (f32)sin(0.017453292f * *(f32*)(npc + 0x530)) * -c1;
        pos.y += 24.0f * -(f32)cos(0.017453292f * *(f32*)(npc + 0x530));

        u8 setup[0x60];
        memset(setup, 0, 0x60);
        *(s32*)(setup + 0x4) = 0xfa0;
        *(s32*)(setup + 0x8) = 0xfa0;
        *(s32*)(setup + 0x50) = *(s32*)(npc + 0x508);
        *(s32*)(setup + 0x54) = *(s32*)(npc + 0x2ec);
        *(s32*)(setup + 0x58) = 4;

        s32 kind = *(s32*)(npc + 0x49c);
        s32 enemyId;
        if (kind == 0x96) {
            enemyId = 0x119;
        } else if (kind == 0x98) {
            enemyId = 0x11a;
        } else {
            enemyId = 0x179;
        }

        u8* child = npcEntryFromSetupEnemy(0, &pos, enemyId, setup);
        *(f32*)(child + 0x514) = *(f32*)(npc + 0x530);
        *(f32*)(child + 0x518) = *(f32*)(npc + 0x534);
        *(u8*)(child + 0x110) = 1;
        *(f32*)(child + 0xb4) = 0.0f;
        *(f32*)(child + 0xb8) = 90.0f + -*(f32*)(npc + 0x534);
        *(f32*)(child + 0xbc) = 90.0f + *(f32*)(npc + 0x530);
        *(u32*)(child + 0x88) |= 0x40;
        *(u8**)(evt + 0x74) = child;
        *(s32*)(evt + 0x78) = *(s32*)(child + 0x390);
    }

    u8* child = *(u8**)(evt + 0x74);
    if (*(s32*)(evt + 0x78) != 0) {
        if (evtCheckID(*(s32*)(evt + 0x78)) != 0) {
            return 0;
        }
        *(s32*)(evt + 0x78) = 0;
    }
    if (*(s32*)(evt + 0x78) == 0) {
        u8* e = evtEntry(npcGetScript(child, 1), 0, 0x20);
        *(u8**)(e + 0x168) = child;
        *(s32*)(child + 0x394) = *(s32*)(e + 0x158);
        *(s32*)(child + 0x42c) = 0;
        *(s32*)(child + 0x428) = 0;
        return 2;
    }
    return 0;
}
}
