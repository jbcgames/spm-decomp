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

extern u8* lbl_805ae9f0;
u8* marioGetPtr(void);
s32 irand(s32);
u8* npcGetWorkPtr(void);
f64 fabs(f64);

s32 func_801e2218(Vec* out);

s32 func_801e2218(Vec* out) {
    u8* mario = marioGetPtr();
    u8* wp = lbl_805ae9f0;
    Vec cands[5];
    Vec zero = {0.0f, 0.0f, 0.0f};
    cands[0] = zero;
    cands[1] = zero;
    cands[2] = zero;
    cands[3] = zero;
    cands[4] = zero;

    s32 count = 0;
    u8* a = *(u8**)(wp + 0x8);
    u8* b = a + 0x130;
    for (s32 i = 0; i < *(s32*)(wp + 0x4) - 2; i++, a += 0x130, b += 0x130) {
        Vec mid;
        mid.x = 0.5f * (*(f32*)(a + 0x18) + *(f32*)(b + 0x18));
        mid.y = (0.5f * (*(f32*)(a + 0x1c) + *(f32*)(b + 0x1c)) - 60.0f) + 25.0f * (*(f32*)(a + 0x40) + *(f32*)(b + 0x40));
        mid.z = 0.5f * (*(f32*)(a + 0x20) + *(f32*)(b + 0x20));
        f32 dx = (f32)fabs(*(f32*)(mario + 0x5c) - mid.x);
        if (dx <= 200.0f && dx >= 100.0f) {
            cands[count++] = mid;
            if (count >= 5) break;
        }
    }
    if (count <= 0) {
        return 0;
    }
    for (s32 tries = 0; tries < 0x14; tries++) {
        s32 idx = irand(count - 1);
        *out = cands[idx];
        s32 nearCount = 0;
        u8* nw = npcGetWorkPtr();
        s32 n = *(s32*)(nw + 0x4);
        u8* npc = *(u8**)(nw + 0x8);
        for (s32 j = 0; j < n; j++, npc += 0x748) {
            u32 flags = *(u32*)(npc + 0x8);
            if ((flags & 1) && *(s32*)(npc + 0x2f8) != 6 && *(s32*)(npc + 0x2f8) != 7 && (flags & ~1u) == 0) {
                s32 kind = *(s32*)(npc + 0x49c);
                if (kind == 0x1c3 || kind == 0x1c2) {
                    if ((f32)fabs(out->x - *(f32*)(npc + 0x2a0)) <= 120.0f) {
                        nearCount++;
                    }
                }
            }
        }
        if (nearCount < 4) {
            return 1;
        }
    }
    return 0;
}
}
