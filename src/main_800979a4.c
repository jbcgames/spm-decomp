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

extern char lbl_80329440[];
void* effEntry(void);
void* __memAlloc(s32 heap, u32 size);
void func_80097bf4(void*);
s32 func_8005fc64(const char*, const char*);
s32 func_8005fe84(s32);
f32 frand(f32);
void sincosf(f32, f32*, f32*);

void* func_800979a4(s32 a0, f32 x, f32 y, f32 z);

void* func_800979a4(s32 a0, f32 x, f32 y, f32 z) {
    u8* eff = (u8*)effEntry();
    *(const char**)(eff + 0x14) = lbl_80329440;
    u8* w = (u8*)__memAlloc(4, 0x178);
    *(void**)(eff + 0xc) = w;
    *(void**)(eff + 0x10) = (void*)func_80097bf4;
    *(u16*)(eff + 0x0) |= 2;

    *(s32*)(w + 0x0) = a0;
    *(s32*)(w + 0x4) = 0;
    *(s32*)(w + 0x18) = func_8005fc64(lbl_80329440 + 0xc, lbl_80329440 + 0x18);
    *(s32*)(w + 0x1c) = func_8005fc64(lbl_80329440 + 0xc, lbl_80329440 + 0x1a);
    *(s32*)(w + 0x20) = func_8005fc64(lbl_80329440 + 0x1c, lbl_80329440 + 0x20);
    *(s32*)(w + 0x24) = func_8005fc64(lbl_80329440 + 0xc, lbl_80329440 + 0x20);

    *(f32*)(w + 0xc) = x;
    *(f32*)(w + 0x10) = y;
    *(f32*)(w + 0x14) = z;
    *(s32*)(w + 0x28) = 0;

    u8* p = w;
    for (s32 i = 0; i < 6; i++) {
        f32 s, c;
        *(s32*)(p + 0x30) = 1;
        s32 idx = *(s32*)(w + 0x28);
        *(s32*)(p + 0x48) = idx % 8;
        *(s32*)(w + 0x28) = idx + 1;
        *(s32*)(p + 0x44) = -i * 5;
        sincosf(frand(360.0f), &s, &c);
        f32 vx = s * 150.0f;
        *(f32*)(p + 0x34) = vx;
        f32 vy = c * 150.0f;
        *(f32*)(p + 0x38) = vy;
        *(f32*)(p + 0x3c) = -vx / 30.0f;
        *(f32*)(p + 0x40) = -vy / 30.0f;
        p += 0x1c;
    }

    *(s32*)(w + 0xd8) = 0;
    *(s16*)(w + 0xdc) = 0;
    *(s16*)(w + 0xde) = (s16)func_8005fe84(*(s32*)(w + 0x1c));
    *(s16*)(w + 0xe0) = 0;
    *(s16*)(w + 0xe2) = 0;
    *(f32*)(w + 0xe4) = 1.0f;

    u8* q = w;
    for (s32 i = 0; i < 6; i++) {
        *(s32*)(q + 0xe8) = 0;
        *(s32*)(q + 0xfc) = -i * 10;
        *(f32*)(q + 0xec) = frand(360.0f);
        *(f32*)(q + 0xf0) = frand(360.0f);
        *(f32*)(q + 0xf4) = frand(3.0f) - 1.5f;
        *(f32*)(q + 0xf8) = frand(3.0f) - 1.5f;
        q += 0x18;
    }

    *(u8*)(w + 0x2c) = 0;
    return eff;
}
}
