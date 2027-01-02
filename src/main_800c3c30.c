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

extern char lbl_8032b618[];
void* effEntry(void);
void* __memAlloc(s32 heap, u32 size);
void func_800c3edc(void*);
void func_800c39bc(u8*, s32);
u8* marioGetPtr(void);
u8* guideGetWork(void);
void spsndSFXOn_3D(const char*, Vec*);

void* func_800c3c30(s32 a0, s32 a1, s32 a2, s32 a3, f32 x, f32 y, f32 z, f32 f4, f32 f5);

void* func_800c3c30(s32 a0, s32 a1, s32 a2, s32 a3, f32 x, f32 y, f32 z, f32 f4, f32 f5) {
    u8* eff = (u8*)effEntry();
    *(const char**)(eff + 0x14) = lbl_8032b618;
    *(s32*)(eff + 0x8) = 1;
    u8* w = (u8*)__memAlloc(4, 0x78);
    *(void**)(eff + 0xc) = w;
    *(void**)(eff + 0x10) = (void*)func_800c3edc;

    *(s32*)(w + 0x0) = a0;
    *(s32*)(w + 0x3c) = a1;
    if (a3 < 0) {
        a3 = 10000;
    }
    *(s32*)(w + 0x40) = a3;
    *(s32*)(w + 0x30) = a3;
    *(s32*)(w + 0x34) = 0;
    *(s32*)(w + 0x44) = a2;
    *(f32*)(w + 0x24) = 0.0f;
    *(s32*)(w + 0x48) = 0xff;
    *(s32*)(w + 0x4c) = 5;
    *(f32*)(w + 0x10) = x;
    *(f32*)(w + 0x14) = 3.0f + y;
    *(f32*)(w + 0x18) = z;
    *(f32*)(w + 0x1c) = f5;
    *(f32*)(w + 0x20) = f4;
    *(s32*)(w + 0x54) = 0;
    *(f32*)(w + 0x2c) = 1.0f;
    func_800c39bc(w, 1);

    if (a0 == 6) {
        *(f32*)(w + 0x24) = -450.0f;
    }
    s32 target = *(s32*)(w + 0x44);
    if (target == -1) {
        u8* m = marioGetPtr();
        x += *(f32*)(m + 0x5c);
        y += *(f32*)(m + 0x60);
        z += *(f32*)(m + 0x64);
    } else if (target == -2) {
        u8* g = guideGetWork();
        x += *(f32*)(g + 0x40);
        y += *(f32*)(g + 0x44);
        z += *(f32*)(g + 0x48);
    } else if (target != 0) {
        u8* p = (u8*)target;
        x = *(f32*)(p + 0x2a0);
        y = *(f32*)(p + 0x2a4);
        z = *(f32*)(p + 0x2a8);
    }

    if (a2 == -1 || a2 == -2 || a2 == -3) {
        if (a0 == 0) {
            Vec v = {x, y, z};
            spsndSFXOn_3D(lbl_8032b618 + 0xa, &v);
        } else if (a0 == 1) {
            Vec v = {x, y, z};
            spsndSFXOn_3D(lbl_8032b618 + 0x1b, &v);
        }
    } else if (a2 != 0 && a2 != -1) {
        if (a0 == 0) {
            Vec v = {x, y, z};
            spsndSFXOn_3D(lbl_8032b618 + 0xa, &v);
        } else if (a0 == 1) {
            Vec v = {x, y, z};
            spsndSFXOn_3D(lbl_8032b618 + 0x1b, &v);
        }
    }
    return eff;
}
}
