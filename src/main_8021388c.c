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

s32 evtGetValue(u8*, s32);
f32 evtGetFloat(u8*, s32);
s32 hitCheckAttr(s32, f32*, f32*, f32*, f32*, f32*, f32*, f32*, f32, f32, f32, f32, f32, f32);
void* memset(void*, s32, u32);
u8* npcEntryFromSetupEnemy(s32, Vec*, s32, void*);
void npcFinishFlipInstant(u8*);
u8* npcGetPartById(u8*, s32);
s32 evtCheckID(s32);
void* npcGetScript(u8*, s32);
u8* evtEntry(void*, s32, s32);

s32 func_8021388c(u8* evt, s32 isFirstCall);

s32 func_8021388c(u8* evt, s32 isFirstCall) {
    s32* args = *(s32**)(evt + 0x14);
    s32 idx = evtGetValue(evt, args[0]);
    f32 x = evtGetFloat(evt, args[1]);
    f32 y = evtGetFloat(evt, args[2]);
    f32 z = evtGetFloat(evt, args[3]);
    u8* npc = *(u8**)(evt + 0x168);

    if (isFirstCall != 0) {
        Vec pos;
        pos.x = x;
        pos.y = y;
        pos.z = z;
        f32 hx, hy, hz, dist, nx, ny, nz;
        dist = 500.0f;
        if (hitCheckAttr(0x20000000, &hx, &hy, &hz, &dist, &nx, &ny, &nz, x, y + 1.0f, z, 0.0f, -1.0f, 0.0f) != 0) {
            pos.y = 80.0f + hy;
        }
        pos.y += 80.0f;
        pos.x += 40.0f * ((f32)idx - 3.5f);

        u8 setup[0x60];
        memset(setup, 0, 0x60);
        *(s32*)(setup + 0x4) = 0xfa0;
        *(s32*)(setup + 0x8) = 0xfa0;
        *(s32*)(setup + 0x50) = *(s32*)(npc + 0x508);
        *(s32*)(setup + 0x54) = *(s32*)(npc + 0x2ec);
        *(s32*)(setup + 0x58) = 0xffff;
        *(f32*)(setup + 0x5c) = *(f32*)(npc + 0x618);

        u8* child = npcEntryFromSetupEnemy(0, &pos, 0x25, setup);
        *(u8**)(evt + 0x74) = child;
        *(s32*)(child + 0x2ec) = 0;
        npcFinishFlipInstant(child);
        *(s32*)(evt + 0x78) = *(s32*)(child + 0x390);
        *(s32*)(child + 0x510) = -1;
        *(s32*)(child + 0x514) = idx;
        *(s32*)(child + 0x518) = 9;
        *(s32*)(child + 0x51c) = (8 - idx) * 300;
        *(u32*)(child + 0xc) |= 0x800000u;
        u8* p1 = npcGetPartById(child, 1);
        *(u32*)(p1 + 0x2c) |= 6;
        *(u32*)(child + 0x88) |= 0x80;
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
