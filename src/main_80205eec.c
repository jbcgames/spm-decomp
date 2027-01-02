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

extern u32 lbl_804918f8[];
f32 func_801c38a4(u8*);
void effSoftDelete(void*);
void evtDeleteID(s32);
u8* evtEntry(void*, s32, s32);

s32 func_80205eec(u8* npc, u8* other);

s32 func_80205eec(u8* npc, u8* other) {
    u8* work = *(u8**)(npc + 0x534);
    if (other == NULL) {
        return 0;
    }
    *(f32*)(npc + 0x460) = 1.0f;
    *(f32*)(npc + 0x450) = 0.0f;
    f32 w1 = 0.5f * func_801c38a4(npc);
    f32 w2 = 0.5f * func_801c38a4(other);
    f32 dist = 5.0f + (w1 + w2);

    switch (*(s32*)(other + 0x314)) {
        case 0:
            *(s32*)(npc + 0x524) = 3;
            break;
        case 1:
            *(s32*)(npc + 0x524) = 2;
            break;
        case 2:
            if (*(s32*)(other + 0x40c) == 0) {
                *(s32*)(npc + 0x524) = 3;
            } else {
                *(s32*)(npc + 0x524) = 0;
            }
            break;
        case 5:
            *(s32*)(npc + 0x524) = 1;
            break;
        case 3:
            if (*(s32*)(other + 0x40c) == 0) {
                *(s32*)(npc + 0x524) = 3;
            } else {
                *(s32*)(npc + 0x524) = 0;
            }
            break;
        default:
            *(s32*)(npc + 0x524) = 0;
            break;
    }

    if (*(s32*)(npc + 0x524) == 0) {
        *(s32*)(npc + 0x524) = 2;
    }

    if (*(s32*)(npc + 0x524) != 3) {
        *(f32*)(other + 0x2a0) = *(f32*)(npc + 0x2a0);
        *(f32*)(other + 0x2a4) = *(f32*)(npc + 0x2a4);
        *(f32*)(other + 0x2a8) = *(f32*)(npc + 0x2a8);
        if (*(s32*)(npc + 0x2ec) == 0) {
            if (*(s32*)(npc + 0x508) == 1) {
                *(f32*)(other + 0x2a0) = *(f32*)(npc + 0x2a0) + dist;
            } else {
                *(f32*)(other + 0x2a0) = *(f32*)(npc + 0x2a0) - dist;
            }
        } else {
            if (*(s32*)(npc + 0x508) == 1) {
                *(f32*)(other + 0x2a8) = *(f32*)(npc + 0x2a8) + dist;
            } else {
                *(f32*)(other + 0x2a8) = *(f32*)(npc + 0x2a8) - dist;
            }
        }
    }

    Vec zero = {0.0f, 0.0f, 0.0f};
    *(f32*)(other + 0x3b8) = 0.0f;
    *(s32*)(other + 0x2f8) = 2;
    *(s32*)(other + 0x38c) = 0;
    *(Vec*)(other + 0xb4) = zero;
    if (*(void**)(other + 0x318) != NULL) {
        effSoftDelete(*(void**)(other + 0x318));
        *(void**)(other + 0x318) = NULL;
    }
    *(s32*)(npc + 0x528) = *(s32*)(other + 0x0);
    evtDeleteID(*(s32*)(npc + 0x394));
    u8* e = evtEntry(lbl_804918f8, 0, 0x20);
    *(u8**)(work + 0x10) = e;
    *(u8**)(e + 0x168) = npc;
    *(s32*)(npc + 0x394) = *(s32*)(e + 0x158);
    *(s32*)(npc + 0x42c) = 0;
    *(s32*)(npc + 0x428) = 0;
    return 0;
}
}
