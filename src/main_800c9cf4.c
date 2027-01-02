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

extern f32 lbl_805ae8c0;
extern f32 lbl_8032b780[];
extern u16 lbl_8032b770[];
u8* camGetPtr(s32);
void marioGetGravUnitDown(Vec*);
f32 angleABf(f32, f32, f32, f32);
void iconDispGxCol(Mtx34, u16, u16, GXColor*);

void func_800c9cf4(s32 camId, u8* eff);

void func_800c9cf4(s32 camId, u8* eff) {
    u8* w = *(u8**)(eff + 0xc);
    camGetPtr(camId);
    Mtx34 base, rotZ, rotY, tmp;
    PSMTXTrans(base, *(f32*)(w + 0x4), *(f32*)(w + 0x8), *(f32*)(w + 0xc));
    Vec grav;
    marioGetGravUnitDown(&grav);
    f32 ang = angleABf(0.0f, 0.0f, grav.x, grav.y);
    PSMTXRotRad(rotZ, 'z', 0.017453292f * ang);
    PSMTXConcat(base, rotZ, base);

    s32 idx = (s32)lbl_805ae8c0;
    s32 next = idx + 1;
    if ((u32)next >= 0x14) next = 0;
    f32 cur = lbl_805ae8c0;
    f32 t = cur - (f32)idx;
    f32 yoff = lbl_8032b780[idx] + t * (lbl_8032b780[next] - lbl_8032b780[idx]);
    f32 nval = cur + 0.8f;
    lbl_805ae8c0 = nval;
    if ((u32)(s32)nval >= 0x14) {
        lbl_805ae8c0 = 0.0f;
    }

    PSMTXTrans(tmp, 0.0f, yoff - 5.0f, 0.0f);
    PSMTXConcat(base, tmp, base);

    f32 camAng = *(f32*)(camGetPtr(camId) + 0x180);
    PSMTXRotRad(rotY, 'y', 0.017453292f * (*(f32*)(w + 0x10) + -camAng));
    f32 sc = *(f32*)(w + 0x18) * *(f32*)(w + 0x14);
    PSMTXScale(tmp, sc, sc, sc);
    PSMTXConcat(base, rotY, base);
    PSMTXConcat(base, tmp, base);

    u16 flags = 0x40;
    if (*(s32*)(w + 0x20) != 5) {
        flags |= 0x20;
    }
    GXColor col;
    col.r = 0xff;
    col.g = 0xff;
    col.b = 0xff;
    col.a = (u8)*(s32*)(w + 0x28);
    if (yoff < 2.0f || *(s32*)(w + 0x0) == 4) {
        GXColor c1 = col;
        iconDispGxCol(base, flags, lbl_8032b770[*(s32*)(w + 0x0)], &c1);
    } else {
        GXColor c2 = col;
        iconDispGxCol(base, flags, 0x29, &c2);
    }
}
}
