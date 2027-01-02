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

extern u8* lbl_805aea10;
u8* npcIdToPtr(u32);

s32 func_8022ab38(u8* evt, s32 isFirstCall);

s32 func_8022ab38(u8* evt, s32 isFirstCall) {
    (void)evt;
    if (isFirstCall != 0) {
        for (s32 i = 0; i < 3; i++) {
            u8* entry = lbl_805aea10 + i * 0x120;
            *(s32*)(entry + 0x2e8) = 0;
            *(f32*)(entry + 0x2ec) = 1.0f;
            *(s32*)(entry + 0x2f0) = 0;
            u8* npc = npcIdToPtr(0x10000000u | (u32)(i + 10));
            if (npc != NULL) {
                *(Vec*)(lbl_805aea10 + i * 0x120 + 0x3b4) = *(Vec*)(npc + 0x2a0);
            } else {
                Vec v = {0.0f, 0.0f, 0.0f};
                v.z = 25.0f * (f32)i - 25.0f;
                *(Vec*)(lbl_805aea10 + i * 0x120 + 0x3b4) = v;
            }
            for (s32 j = 0; j < 16; j++) {
                u8* e = lbl_805aea10 + i * 0x120;
                *(Vec*)(e + 0x2f4 + j * 0xc) = *(Vec*)(e + 0x3b4);
            }
        }
        *(u16*)(lbl_805aea10 + 0x0) |= 0x10;
    }
    if (*(u16*)(lbl_805aea10 + 0x0) & 0x10) {
        return 0;
    }
    return 2;
}
}
