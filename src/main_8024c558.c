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

void iconDispGxCol(Mtx34, u16, u16, GXColor*);
void animPoseMain(s32);
void animPoseDrawMtx(s32, Mtx34, s32, f32, f32);

void func_8024c558(s32 camId, u8* eff);

void func_8024c558(s32 camId, u8* eff) {
    (void)camId;
    u8* w = *(u8**)(eff + 0xc);
    Vec pos;
    pos.x = -120.0f;
    pos.y = 90.0f;
    pos.z = 0.0f;
    Mtx34 mtx, rot;
    for (s32 i = 0; i < *(s32*)(w + 0x8); i++) {
        PSMTXTrans(mtx, pos.x, pos.y, 0.0f);
        GXColor col = {0xff, 0xff, 0xff, 0xff};
        u16 icon = (u16)((*(u8*)(w + 0xc + i) != 0) ? 0x1d : 0x1e);
        iconDispGxCol(mtx, 0x4010, icon, &col);
        pos.x += 60.0f;
    }
    f32 px = (*(s32*)(w + 0x8) >= 5) ? 120.0f : pos.x;
    if (*(s32*)(w + 0x18) >= 0) {
        animPoseMain(*(s32*)(w + 0x18));
        PSMTXTrans(mtx, px, 10.0f, 0.0f);
        if (*(s32*)(w + 0x1c) == 0) {
            PSMTXRotRad(rot, 'z', 0.017453292f * (45.0f * (f32)*(s32*)(w + 0x20) / 15.0f));
            PSMTXConcat(mtx, rot, mtx);
        } else if (*(s32*)(w + 0x1c) == 1) {
            PSMTXRotRad(rot, 'z', 0.017453292f * (-45.0f * (f32)*(s32*)(w + 0x20) / 15.0f));
            PSMTXConcat(mtx, rot, mtx);
        }
        animPoseDrawMtx(*(s32*)(w + 0x18), mtx, 1, 0.0f, 10.0f);
        animPoseDrawMtx(*(s32*)(w + 0x18), mtx, 2, 0.0f, 10.0f);
        animPoseDrawMtx(*(s32*)(w + 0x18), mtx, 3, 0.0f, 10.0f);
    }
    if (*(s32*)(w + 0x0) == 0x1e) {
        PSMTXTrans(mtx, px, 10.0f, 0.0f);
        GXColor col = {0xff, 0xff, 0xff, 0xff};
        u16 icon = (u16)((*(u8*)(w + 0xc + *(s32*)(w + 0x8)) != 0) ? 0x22 : 0x23);
        iconDispGxCol(mtx, 0x4010, icon, &col);
    }
}
}
