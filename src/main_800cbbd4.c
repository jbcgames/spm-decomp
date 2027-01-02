#include <common.h>

extern "C" {

typedef struct Vec {
    f32 x, y, z;
} Vec;

typedef f32 Mtx[3][4];

typedef struct GXColor {
    u8 r, g, b, a;
} GXColor;

extern u8 *camGetPtr(s32);
extern void PSMTXTrans(Mtx, f32, f32, f32);
extern void PSMTXRotRad(Mtx, char, f32);
extern void PSMTXScale(Mtx, f32, f32, f32);
extern void PSMTXConcat(Mtx, Mtx, Mtx);
extern void PSMTXRotAxisRad(Mtx, const Vec *, f32);
extern void animPoseSetFlagF0On(s32, s32);
extern void animPoseSetMaterialEvtColor(s32, const GXColor *);
extern void animPoseSetGXFunc(s32, void (*)(s32), s32);
extern void animPoseDrawMtx(s32, Mtx, s32, f32, f32);
extern void func_800cbb60(s32);
extern double sin(double);
extern double cos(double);

void func_800cbbd4(s32 camId, u8 *eff);

void func_800cbbd4(s32 camId, u8 *eff) {
    u8 *work = *(u8 **)(eff + 0xc);
    camGetPtr(camId);
    s32 type = *(s32 *)(work + 0);
    s32 poseId = *(s32 *)(work + 0x2c);

    Mtx m1, m2, m3, m4;
    PSMTXTrans(m1, *(f32 *)(work + 4), *(f32 *)(work + 8), *(f32 *)(work + 0xc));
    PSMTXRotRad(m3, 'y', 0.01745329238474369f * -*(f32 *)(camGetPtr(camId) + 0x180));
    PSMTXScale(m2, *(f32 *)(work + 0x10), *(f32 *)(work + 0x10), *(f32 *)(work + 0x10));
    PSMTXConcat(m1, m3, m1);
    PSMTXConcat(m1, m2, m4);

    for (s32 pass = 0; pass < 2; pass++) {
        s32 off4 = (1 - pass) * 4;
        s32 off5 = (1 - pass) * 5;
        u8 *p = *(u8 **)(eff + 0xc) + 0x30;
        for (s32 i = 1; i < *(s32 *)(eff + 8); i++, p += 0x30) {
            if (pass == 0) {
                animPoseSetFlagF0On(poseId, 0x2000);
                GXColor col = {0x00, 0x00, 0x00, 0x60};
                animPoseSetMaterialEvtColor(poseId, &col);
            } else {
                animPoseSetFlagF0On(poseId, 0x2000);
                GXColor col = {0xff, 0xff, 0xff, 0xfe};
                animPoseSetMaterialEvtColor(poseId, &col);
            }

            if (type == 7) {
                PSMTXTrans(m1, *(f32 *)(p + 4) + (f32)off4, *(f32 *)(p + 8) - (f32)off4, *(f32 *)(p + 0xc));
                PSMTXScale(m2, *(f32 *)(p + 0x10), *(f32 *)(p + 0x10), *(f32 *)(p + 0x10));
                PSMTXConcat(m4, m1, m1);
                PSMTXConcat(m1, m2, m1);
            } else {
                Vec axis;
                axis.x = 0.0f;
                axis.y = 0.0f;
                axis.z = 0.0f;
                axis.x = (f32)cos(0.01745329238474369f * *(f32 *)(p + 0x1c));
                axis.z = (f32)sin(0.01745329238474369f * *(f32 *)(p + 0x1c));
                PSMTXTrans(m1, *(f32 *)(p + 4) + (f32)off5, *(f32 *)(p + 8) - (f32)off5, *(f32 *)(p + 0xc));
                PSMTXScale(m2, *(f32 *)(p + 0x10), *(f32 *)(p + 0x10), *(f32 *)(p + 0x10));
                PSMTXConcat(m1, m2, m1);
                PSMTXRotAxisRad(m3, &axis, 0.01745329238474369f * -*(f32 *)(p + 0x18));
                PSMTXConcat(m1, m3, m1);
                PSMTXConcat(m4, m1, m1);
            }

            animPoseSetGXFunc(poseId, func_800cbb60, 0);
            animPoseDrawMtx(poseId, m1, 1, 0.0f, 0.8f);
            animPoseDrawMtx(poseId, m1, 2, 0.0f, 0.8f);
            animPoseDrawMtx(poseId, m1, 3, 0.0f, 0.8f);
        }
    }
}

}
