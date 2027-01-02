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

s32 func_800630b8(void*, s32, s32, Mtx34);
u32 func_80063130(void*, s32);
void func_8005fab0(GXColor*);
void func_8005fb5c(s32);
void func_8005f82c(s32, Mtx34, f32);

void func_800a7ab8(s32 camId, u8* eff);

void func_800a7ab8(s32 camId, u8* eff) {
    (void)camId;
    u8* w = *(u8**)(eff + 0xc);
    u8* p = w;
    s32 off = 0;
    for (s32 i = 0; i < *(s32*)(w + 0x10); i++, p += 8, off += 0x2c) {
        if (*(u8*)(p + 0x18) == 0) continue;
        s32 frame = *(s32*)(w + 0xc8);
        u8* sub = *(u8**)(w + 0x14) + off;
        s32 handle = *(s32*)(w + 0xc0 + *(s32*)(p + 0x1c) * 4);
        Mtx34 m0, m1, m2, m3;
        if (func_800630b8(w + 0xd8, *(s32*)(sub + 0x0), *(s32*)(sub + 0x4), m0) == 0) {
            continue;
        }
        u32 rgba = func_80063130(w + 0xd8, *(s32*)(sub + 0x0));
        GXColor col;
        col.r = (u8)(rgba >> 24);
        col.g = (u8)(rgba >> 16);
        col.b = (u8)(rgba >> 8);
        col.a = (u8)rgba;
        GXColor c = col;
        func_8005fab0(&c);

        PSMTXTrans(m1, *(f32*)(sub + 0x8), *(f32*)(sub + 0xc), *(f32*)(sub + 0x10));
        if (*(f32*)(sub + 0x1c) != 0.0f) {
            PSMTXRotRad(m3, 'z', 0.017453292f * *(f32*)(sub + 0x1c));
            PSMTXConcat(m1, m3, m1);
        }
        if (*(f32*)(sub + 0x18) != 0.0f) {
            PSMTXRotRad(m3, 'y', 0.017453292f * *(f32*)(sub + 0x18));
            PSMTXConcat(m1, m3, m1);
        }
        if (*(f32*)(sub + 0x14) != 0.0f) {
            PSMTXRotRad(m3, 'x', 0.017453292f * *(f32*)(sub + 0x14));
            PSMTXConcat(m1, m3, m1);
        }
        PSMTXScale(m3, 0.5f * (0.5f * *(f32*)(sub + 0x20)), 0.5f * (0.5f * *(f32*)(sub + 0x24)), 0.5f * (0.5f * *(f32*)(sub + 0x28)));
        PSMTXConcat(m1, m3, m1);
        PSMTXConcat(m0, m1, m2);

        func_8005fb5c(1);
        func_8005f82c(handle, m2, (f32)frame);
        func_8005fb5c(2);
        func_8005f82c(handle, m2, (f32)frame);
        func_8005fb5c(-1);
        GXColor white = {0xff, 0xff, 0xff, 0xff};
        func_8005fab0(&white);
    }
}
}
