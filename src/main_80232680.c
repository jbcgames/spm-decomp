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
f32 evtGetFloat(u8*, s32);
u8* npcGetWorkPtr(void);
f32 func_801c38a4(u8*);
f32 func_801c38b4(u8*);
f64 fabs(f64);
void* memset(void*, s32, u32);
u8* npcEntryFromSetupEnemy(s32, Vec*, s32, void*);
s32 evtCheckID(s32);
void* npcGetScript(u8*, s32);
u8* evtEntry(void*, s32, s32);

s32 func_80232680(u8* evt, s32 isFirstCall);

s32 func_80232680(u8* evt, s32 isFirstCall) {
    u8* npc = *(u8**)(evt + 0x168);
    marioGetPtr();
    s32* args = *(s32**)(evt + 0x14);
    f32 x = evtGetFloat(evt, args[0]);
    f32 y = evtGetFloat(evt, args[1]);
    f32 z = evtGetFloat(evt, args[2]);
    if (isFirstCall != 0) {
        Vec pos;
        pos.x = x;
        pos.y = y;
        pos.z = z;
        s32 ok = 1;
        u8* nw = npcGetWorkPtr();
        u8* p = *(u8**)(nw + 0x8);
        for (s32 i = 0; i < *(s32*)(nw + 0x4); i++, p += 0x748) {
            if ((*(u32*)(p + 0x8) & 1) && *(s32*)(p + 0x49c) == 0x149) {
                f32 w = func_801c38a4(p);
                if ((f32)fabs(*(f32*)(p + 0x2a0) - x) < w) {
                    f32 h = func_801c38b4(p);
                    if ((f32)fabs(*(f32*)(p + 0x2a4) - y) < h) {
                        f32 d = func_801c38a4(p);
                        if ((f32)fabs(*(f32*)(p + 0x2a8) - z) < d) {
                            ok = 0;
                            break;
                        }
                    }
                }
            }
        }
        if (x > 450.0f || x < -450.0f || z > 100.0f || z < -100.0f) {
            ok = 0;
        }
        if (ok == 0) {
            return 2;
        }
        u8 setup[0x60];
        memset(setup, 0, 0x60);
        *(s32*)(setup + 0x4) = 0xfa0;
        *(s32*)(setup + 0x8) = 0xfa0;
        *(s32*)(setup + 0x50) = *(s32*)(npc + 0x508);
        *(s32*)(setup + 0x54) = *(s32*)(npc + 0x2ec);
        *(s32*)(setup + 0x58) = 0xffff;
        *(f32*)(setup + 0x5c) = *(f32*)(npc + 0x618);
        u8* child = npcEntryFromSetupEnemy(0, &pos, 0xbf, setup);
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
