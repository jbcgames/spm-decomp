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

f32 func_801c38a4(u8*);
u8* marioGetPtr(void);
void* memset(void*, s32, u32);
u8* npcEntryFromSetupEnemy(s32, Vec*, s32, void*);
u8* npcGetPartById(u8*, s32);
s32 evtCheckID(s32);
void* npcGetScript(u8*, s32);
u8* evtEntry(void*, s32, s32);

s32 func_802052fc(u8* evt, s32 isFirstCall);

s32 func_802052fc(u8* evt, s32 isFirstCall) {
    u8* npc = *(u8**)(evt + 0x168);
    if (isFirstCall != 0) {
        Vec pos;
        pos.x = *(f32*)(npc + 0x2a0);
        pos.y = *(f32*)(npc + 0x2a4);
        pos.z = *(f32*)(npc + 0x2a8);
        if (*(s32*)(npc + 0x2ec) == 0) {
            f32 w = func_801c38a4(npc);
            pos.x += (f32)*(s32*)(npc + 0x508) * (1.0f + (0.5f * w + 9.0f));
        } else {
            pos.z += 3.5f * (f32)*(s32*)(npc + 0x508);
            u8* mario = marioGetPtr();
            if (*(f32*)(mario + 0x5c) < pos.x) {
                pos.x -= 4.0f;
            } else {
                pos.x += 4.0f;
            }
        }
        u8 setup[0x60];
        memset(setup, 0, 0x60);
        *(s32*)(setup + 0x4) = 0xfa0;
        *(s32*)(setup + 0x8) = 0xfa0;
        *(s32*)(setup + 0x50) = *(s32*)(npc + 0x508);
        *(s32*)(setup + 0x54) = *(s32*)(npc + 0x2ec);
        *(s32*)(setup + 0x58) = 0xffff;
        *(f32*)(setup + 0x5c) = *(f32*)(npc + 0x618);

        s32 enemyId = 0;
        switch (*(s32*)(npc + 0x49c)) {
            case 0x45: enemyId = 0x81; break;
            case 0x47: enemyId = 0x10d; break;
            case 0x49: enemyId = 0x10f; break;
            case 0x4b: enemyId = 0x15d; break;
        }
        u8* child = npcEntryFromSetupEnemy(0, &pos, enemyId, setup);
        *(u8**)(evt + 0x74) = child;
        *(s32*)(npc + 0x53c) = *(s32*)(child + 0x0);
        *(s32*)(child + 0x548) = *(s32*)(npc + 0x0);
        *(s32*)(child + 0x54c) = *(s32*)(npc + 0x0);
        u8* part = npcGetPartById(npc, 1);
        for (s32 i = 0; i < 10; i++) {
            if (*(s32*)(part + 0x2a8 + i * 4) == 0) {
                *(s32*)(part + 0x2a8 + i * 4) = *(s32*)(child + 0x0);
                break;
            }
        }
        *(s32*)(evt + 0x78) = *(s32*)(child + 0x390);
        *(u32*)(child + 0xc) |= 0x800000u;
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
