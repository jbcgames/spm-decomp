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

extern char lbl_8032b7f0[];
extern Vec lbl_8040a298[];
extern f32 lbl_8040a34c[];
void* effEntry(void);
void* __memAlloc(s32 heap, u32 size);
void func_800ca218(void*);
u8* camGetPtr(s32);

void* func_800c9f60(s32 count, s32 a1, s32 dir, f32 x, f32 y, f32 z);

void* func_800c9f60(s32 count, s32 a1, s32 dir, f32 x, f32 y, f32 z) {
    u8* eff = (u8*)effEntry();
    f32 sc1 = 0.8f;
    f32 sc2 = 1.0f;
    if (count <= 0) {
        sc1 = 0.4f;
        count = 1;
        sc2 = 0.7f;
    }
    s32 sign = 1;
    if (dir < 0) {
        dir = -dir;
        sign = -1;
    }
    while (dir > 5) {
        dir -= 5;
    }
    *(const char**)(eff + 0x14) = lbl_8032b7f0;
    *(s32*)(eff + 0x8) = count;
    u8* w = (u8*)__memAlloc(4, (u32)(count * 0x44));
    *(void**)(eff + 0xc) = w;
    *(void**)(eff + 0x10) = (void*)func_800ca218;

    u8* p = w;
    for (s32 i = 0; i < count; i++, p += 0x44) {
        *(f32*)(p + 0x0) = x;
        *(f32*)(p + 0x4) = y;
        *(f32*)(p + 0x8) = z;
        s32 idx = dir % 8;
        dir++;
        Vec* v = &lbl_8040a298[idx];
        *(f32*)(p + 0x18) = sc2 * ((f32)sign * (2.0f * v->x));
        *(f32*)(p + 0x1c) = sc2 * (2.0f * v->y);
        *(f32*)(p + 0x20) = sc2 * (2.0f * v->z);
        *(f32*)(p + 0xc) = sc2 * ((f32)sign * v->x);
        *(f32*)(p + 0x10) = sc2 * v->y;
        *(f32*)(p + 0x14) = sc2 * v->z;
        *(f32*)(p + 0x38) = sc1 * lbl_8040a34c[(i % 8) * 3];
        *(f32*)(p + 0x2c) = 0.0f;
        *(f32*)(p + 0x30) = (f32)(sign * 0x6b);
        *(f32*)(p + 0x34) = -*(f32*)(camGetPtr(5) + 0x180);
        *(s32*)(p + 0x24) = 0xe;
        *(s32*)(p + 0x28) = a1;
        *(s32*)(p + 0x3c) = 0xa;
        *(f32*)(p + 0x40) = 255.0f;
    }
    return eff;
}
}
