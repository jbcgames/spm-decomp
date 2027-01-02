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

extern char lbl_80329688[];
void* effEntry(void);
void* __memAlloc(s32 heap, u32 size);
void func_8009dd38(void*);
f64 cos(f64);
f64 sin(f64);
s32 func_8005fc64(const char*, const char*);
s32 func_8005fe84(s32);

void* func_8009d9f8(s32 a0, s32 a1, f32 x, f32 y, f32 z);

void* func_8009d9f8(s32 a0, s32 a1, f32 x, f32 y, f32 z) {
    u8* eff = (u8*)effEntry();
    *(const char**)(eff + 0x14) = lbl_80329688;
    u8* w = (u8*)__memAlloc(4, 0x13ec);
    *(void**)(eff + 0xc) = w;
    *(void**)(eff + 0x10) = (void*)func_8009dd38;
    *(u16*)(eff + 0x0) |= 2;

    if (a1 <= 0) {
        a1 = 1000;
    }
    *(f32*)(w + 0xc) = x;
    *(f32*)(w + 0x10) = y;
    *(f32*)(w + 0x14) = z;
    *(f32*)(w + 0x18) = 0.0f;
    *(f32*)(w + 0x1c) = 30.0f;
    *(s32*)(w + 0x0) = a0;
    *(s32*)(w + 0x8) = a1;
    *(s32*)(w + 0x4) = 0;
    *(u8*)(w + 0x20) = 0;

    Vec v = {x, y, z};
    (void)v;
    u8* w2 = *(u8**)(eff + 0xc);
    *(f32*)(w2 + 0x24) = -(f32)cos(0.0f);
    *(f32*)(w2 + 0x2c) = (f32)sin(0.0f);
    *(f32*)(w2 + 0x30) = -(f32)sin(0.0f);
    *(f32*)(w2 + 0x38) = (f32)cos(0.0f);
    *(f32*)(w2 + 0x18) = 0.0f;

    *(s32*)(w + 0x3d0) = 0x40;
    *(s32*)(w + 0xbdc) = 0x20;
    *(s32*)(w + 0xfe8) = 0x20;
    *(s32*)(w + 0x40) = 0x20;

    u8* p = w;
    for (s32 i = 0; i < *(s32*)(w + 0x3d0); i++, p += 0x20) {
        *(u8*)(p + 0x3d4) = 0;
    }
    p = w;
    for (s32 i = 0; i < *(s32*)(w + 0xbdc); i++, p += 0x20) {
        *(u8*)(p + 0xbe0) = 0;
    }
    p = w;
    for (s32 i = 0; i < *(s32*)(w + 0xfe8); i++, p += 0x20) {
        *(u8*)(p + 0xfec) = 0;
    }
    p = w;
    for (s32 i = 0; i < *(s32*)(w + 0x40); i++, p += 0x1c) {
        *(u8*)(p + 0x48) = 0;
    }

    *(s32*)(w + 0x3c8) = func_8005fc64(lbl_80329688 + 0x11, lbl_80329688 + 0x21);
    *(s32*)(w + 0xbd4) = func_8005fc64(lbl_80329688 + 0x11, lbl_80329688 + 0x23);
    *(s32*)(w + 0xfe0) = func_8005fc64(lbl_80329688 + 0x11, lbl_80329688 + 0x25);
    *(s32*)(w + 0x3cc) = func_8005fe84(*(s32*)(w + 0x3c8));
    *(s32*)(w + 0xbd8) = func_8005fe84(*(s32*)(w + 0xbd4));
    *(s32*)(w + 0xfe4) = func_8005fe84(*(s32*)(w + 0xfe0));
    *(s32*)(w + 0x44) = 0;
    *(s32*)(w + 0x3c) = 0x1e;
    return eff;
}
}
