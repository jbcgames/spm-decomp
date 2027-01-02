#include <common.h>

extern "C" {

typedef f32 Mtx[3][4];

typedef struct GXColor {
    u8 r, g, b, a;
} GXColor;

extern u8 *camGetPtr(s32);
extern void func_80060cf4(GXColor *, GXColor *, f32);
extern void PSMTXTrans(Mtx, f32, f32, f32);
extern void PSMTXScale(Mtx, f32, f32, f32);
extern void PSMTXRotRad(Mtx, char, f32);
extern void PSMTXConcat(Mtx, Mtx, Mtx);
extern void GXSetNumChans(u8);
extern void GXSetNumTexGens(u8);
extern void GXSetTexCoordGen2(s32, s32, s32, s32, s32, s32);
extern void GXSetNumTevStages(u8);
extern void GXSetTevOrder(s32, s32, s32, s32);
extern void GXSetTevColorOp(s32, s32, s32, s32, s32, s32);
extern void GXSetTevAlphaOp(s32, s32, s32, s32, s32, s32);
extern void GXSetTevColor(s32, GXColor);
extern void GXSetTevColorIn(s32, s32, s32, s32, s32);
extern void GXSetTevAlphaIn(s32, s32, s32, s32, s32);
extern void func_8005fb80(s32, s32);
extern void GXSetCullMode(s32);
extern void GXClearVtxDesc(void);
extern void GXSetVtxDesc(s32, s32);
extern void GXSetVtxAttrFmt(s32, s32, s32, s32, u8);
extern void GXLoadPosMtxImm(Mtx, u32);
extern void GXSetCurrentMtx(u32);
extern void GXBegin(u8, u8, u16);

void func_800cac00(s32 camId, u8 *eff);

void func_800cac00(s32 camId, u8 *eff) {
    u8 *w = *(u8 **)(eff + 0xc);
    u8 *cam = camGetPtr(camId);
    f32 maxY = *(f32 *)(w + 0x28);
    GXColor col1, col2;
    func_80060cf4(&col1, &col2, *(f32 *)(w + 8));

    Mtx mTrans, mScale, mRot, mBase;
    PSMTXTrans(mTrans, *(f32 *)(w + 4), *(f32 *)(w + 8), *(f32 *)(w + 0xc));
    f32 sc = *(f32 *)(w + 0x18);
    PSMTXScale(mScale, sc, sc, sc);
    PSMTXRotRad(mRot, 'y', 0.01745329238474369f * -(*(f32 *)(camGetPtr(camId) + 0x180)));
    PSMTXConcat(mTrans, mRot, mTrans);
    PSMTXConcat(mTrans, mScale, mBase);

    GXSetNumChans(0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x3c, 0, 0x7d);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 0xff);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetTevColor(1, col1);
    GXSetTevColor(2, col2);
    GXSetTevColorIn(0, 4, 2, 8, 0xf);
    GXSetTevAlphaIn(0, 7, 7, 7, 4);
    func_8005fb80(*(s32 *)(w + 0x2c), 0);
    GXSetCullMode(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xd, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xd, 1, 4, 0);

    f32 sz = 8.0f;
    w += 0x30;
    for (s32 i = 1; i < *(s32 *)(eff + 8); i++, w += 0x30) {
        if (*(s32 *)(w + 0x24) != 0) {
            continue;
        }
        PSMTXTrans(mTrans, *(f32 *)(w + 4), *(f32 *)(w + 8), *(f32 *)(w + 0xc));
        f32 psc = *(f32 *)(w + 0x18);
        PSMTXScale(mScale, psc, psc, psc);
        PSMTXConcat(mTrans, mScale, mTrans);
        PSMTXConcat(mBase, mTrans, mTrans);
        if (maxY < mTrans[1][3]) {
            continue;
        }
        PSMTXConcat(*(Mtx *)(cam + 0x54), mTrans, mTrans);
        GXLoadPosMtxImm(mTrans, 0);
        GXSetCurrentMtx(0);
        GXBegin(0x80, 0, 4);
        f32 half = sz / 2.0f;
        f32 nhalf = -sz / 2.0f;
        *(volatile f32 *)0xcc008000 = nhalf;
        *(volatile f32 *)0xcc008000 = half;
        *(volatile f32 *)0xcc008000 = 0.0f;
        *(volatile f32 *)0xcc008000 = 0.0f;
        *(volatile f32 *)0xcc008000 = 0.0f;

        *(volatile f32 *)0xcc008000 = half;
        *(volatile f32 *)0xcc008000 = half;
        *(volatile f32 *)0xcc008000 = 0.0f;
        *(volatile f32 *)0xcc008000 = 1.0f;
        *(volatile f32 *)0xcc008000 = 0.0f;

        *(volatile f32 *)0xcc008000 = half;
        *(volatile f32 *)0xcc008000 = nhalf;
        *(volatile f32 *)0xcc008000 = 0.0f;
        *(volatile f32 *)0xcc008000 = 1.0f;
        *(volatile f32 *)0xcc008000 = 1.0f;

        *(volatile f32 *)0xcc008000 = nhalf;
        *(volatile f32 *)0xcc008000 = nhalf;
        *(volatile f32 *)0xcc008000 = 0.0f;
        *(volatile f32 *)0xcc008000 = 0.0f;
        *(volatile f32 *)0xcc008000 = 1.0f;
    }
}

}
