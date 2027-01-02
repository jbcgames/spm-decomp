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

extern char lbl_80329590[];
void* effEntry(void);
void* __memAlloc(s32 heap, u32 size);
void func_8009a700(void*);
s32 func_8005fc64(const char*, const char*);
s32 func_8005fe84(s32);
f32 frand(f32);
void func_80063198(void*);

void* func_8009a45c(f32 x, f32 y, f32 z);

void* func_8009a45c(f32 x, f32 y, f32 z) {
    u8* eff = (u8*)effEntry();
    *(const char**)(eff + 0x14) = lbl_80329590;
    u8* w = (u8*)__memAlloc(4, 0x114);
    *(void**)(eff + 0xc) = w;
    *(void**)(eff + 0x10) = (void*)func_8009a700;
    *(u16*)(eff + 0x0) |= 2;

    *(s32*)(w + 0x18) = func_8005fc64(lbl_80329590, lbl_80329590 + 0xb);
    *(s32*)(w + 0x1c) = func_8005fc64(lbl_80329590, lbl_80329590 + 0xf);
    *(s32*)(w + 0x20) = func_8005fc64(lbl_80329590, lbl_80329590 + 0x13);
    *(s32*)(w + 0x24) = func_8005fc64(lbl_80329590, lbl_80329590 + 0x17);
    *(s32*)(w + 0x28) = func_8005fc64(lbl_80329590, lbl_80329590 + 0x19);
    *(s32*)(w + 0x2c) = func_8005fc64(lbl_80329590, lbl_80329590 + 0x1c);

    *(s32*)(w + 0x0) = 0;
    *(f32*)(w + 0x4) = x;
    *(f32*)(w + 0x8) = y;
    *(f32*)(w + 0xc) = z;
    *(f32*)(w + 0x14) = 0.0f;
    *(f32*)(w + 0x44) = 0.0f;
    *(f32*)(w + 0x48) = -2.0f;
    *(s32*)(w + 0x34) = 0;
    *(s32*)(w + 0x38) = func_8005fe84(*(s32*)(w + 0x18));
    *(s32*)(w + 0x3c) = func_8005fe84(*(s32*)(w + 0x1c));
    *(s32*)(w + 0x40) = func_8005fe84(*(s32*)(w + 0x20));
    *(s32*)(w + 0x4c) = 1;
    *(s32*)(w + 0x50) = 0;
    *(s32*)(w + 0x54) = func_8005fe84(*(s32*)(w + 0x24));
    *(s32*)(w + 0xf4) = func_8005fe84(*(s32*)(w + 0x28));

    *(f32*)(w + 0x64) = 0.0f;
    *(f32*)(w + 0x6c) = 0.0f;
    *(f32*)(w + 0x68) = 0.0f;
    *(f32*)(w + 0x70) = 0.0f;
    *(f32*)(w + 0x78) = 0.0f;
    *(f32*)(w + 0x74) = 3.0f;

    *(f32*)(w + 0x98) = 40.0f;
    *(f32*)(w + 0xa0) = 30.0f;
    *(f32*)(w + 0x9c) = 10.0f;
    *(f32*)(w + 0xa4) = 0.0f;
    *(f32*)(w + 0xac) = 0.0f;
    *(f32*)(w + 0xa8) = -3.0f;

    *(f32*)(w + 0xcc) = 60.0f;
    *(f32*)(w + 0xd4) = 10.0f;
    *(f32*)(w + 0xd0) = 90.0f;
    *(f32*)(w + 0xd8) = 0.0f;
    *(f32*)(w + 0xe0) = 0.0f;
    *(f32*)(w + 0xdc) = 2.0f;

    u8* p = w;
    for (s32 i = 0; i < 3; i++) {
        *(s32*)(p + 0x58) = 0;
        *(s32*)(p + 0x5c) = 0;
        *(f32*)(p + 0x7c) = 0.0f;
        *(f32*)(p + 0x80) = 0.0f;
        *(f32*)(p + 0x84) = frand(10.0f) - 5.0f;
        *(f32*)(p + 0x88) = 6.0f + frand(2.0f);
        p += 0x34;
    }

    *(s32*)(w + 0x30) = 0;
    *(f32*)(w + 0x10) = 1.0f;
    func_80063198(w + 0xf8);
    return eff;
}
}
