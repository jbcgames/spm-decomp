#include <common.h>

typedef f32 Mtx34[3][4];

typedef struct {
    u8 r, g, b, a;
} GXColor;

typedef struct {
    u32 pad[8];
} GXTexObj;

typedef struct {
    /* 0x00 */ u8 pad00[0x54];
    /* 0x54 */ Mtx34 viewMtx;
} Cam800bad84;

typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 y;
    /* 0x0C */ f32 z;
    /* 0x10 */ f32 offX;
    /* 0x14 */ f32 offY;
    /* 0x18 */ u8 pad18[0xC];
    /* 0x24 */ f32 scale;
    /* 0x28 */ u32 unk28;
    /* 0x2C */ s32 texFrame0;
    /* 0x30 */ s32 texFrame1;
    /* 0x34 */ u32 unk34;
    /* 0x38 */ u8 flipX;
    /* 0x39 */ u8 pad39[3];
    /* 0x3C */ f32 rotY;
    /* 0x40 */ f32 rotZ;
} Work800bad84;

typedef struct {
    /* 0x00 */ u8 pad00[0xC];
    /* 0x0C */ Work800bad84 *work;
} Entry800bad84;

#define GX_FIFO_F32 (*(volatile f32 *)0xCC008000)

extern "C" {
extern const s32 lbl_8032b258[];
Cam800bad84 *camGetPtr(s32 id);
void PSMTXTrans(Mtx34 dest, f32 x, f32 y, f32 z);
void PSMTXRotRad(Mtx34 dest, char axis, f32 rad);
void PSMTXScale(Mtx34 dest, f32 x, f32 y, f32 z);
void PSMTXConcat(const Mtx34 a, const Mtx34 b, Mtx34 ab);
void effGetTexObj(s32 id, GXTexObj *obj);
void GXLoadTexObj(const GXTexObj *obj, s32 id);
void GXSetNumChans(u8 num);
void GXSetChanCtrl(s32 chan, s32 enable, s32 ambSrc, s32 matSrc, s32 lightMask, s32 diffFn, s32 attnFn);
void GXSetNumTexGens(u8 num);
void GXSetTexCoordGen2(s32 dst, s32 type, s32 src, u32 mtx, s32 norm, u32 postMtx);
void GXSetNumTevStages(u8 num);
void GXSetTevOrder(s32 stage, s32 coord, s32 map, s32 color);
void GXSetTevColorOp(s32 stage, s32 op, s32 bias, s32 scale, s32 clamp, s32 outReg);
void GXSetTevAlphaOp(s32 stage, s32 op, s32 bias, s32 scale, s32 clamp, s32 outReg);
void GXSetTevColorIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
void GXSetTevAlphaIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
void GXSetTevColor(s32 id, GXColor color);
void GXSetCullMode(s32 mode);
void GXClearVtxDesc(void);
void GXSetVtxDesc(s32 attr, s32 type);
void GXSetVtxAttrFmt(s32 vtxfmt, s32 attr, s32 cnt, s32 type, u8 frac);
void GXLoadTexMtxImm(const Mtx34 mtx, u32 id, s32 type);
void GXLoadPosMtxImm(const Mtx34 mtx, u32 id);
void GXSetChanMatColor(s32 chan, GXColor color);
void GXBegin(u8 type, u8 vtxfmt, u16 nverts);
void func_800bad84(s32 camId, Entry800bad84 *entry);
}

void func_800bad84(s32 camId, Entry800bad84 *entry) {
    Mtx34 baseMtx;
    Mtx34 tmpMtx;
    Mtx34 posMtx;
    GXTexObj texObj;
    Work800bad84 *wp = entry->work;
    Cam800bad84 *cam = camGetPtr(camId);

    PSMTXTrans(baseMtx, wp->x, wp->y, wp->z);
    PSMTXRotRad(tmpMtx, 'z', 0.017453292f * wp->rotZ);
    PSMTXConcat(baseMtx, tmpMtx, baseMtx);
    PSMTXTrans(tmpMtx, 0.0f, 0.0f, 5.0f);
    PSMTXConcat(baseMtx, tmpMtx, baseMtx);
    PSMTXRotRad(tmpMtx, 'y', 0.017453292f * wp->rotY);
    PSMTXConcat(baseMtx, tmpMtx, baseMtx);

    if (wp->flipX != 0) {
        PSMTXScale(tmpMtx, -1.0f, 1.0f, 1.0f);
        PSMTXConcat(baseMtx, tmpMtx, baseMtx);
    }

    PSMTXScale(tmpMtx, wp->scale, wp->scale, 1.0f);
    PSMTXConcat(baseMtx, tmpMtx, baseMtx);
    PSMTXTrans(tmpMtx, wp->offX, wp->offY, 0.0f);
    PSMTXConcat(baseMtx, tmpMtx, baseMtx);
    PSMTXConcat(cam->viewMtx, baseMtx, posMtx);

    effGetTexObj(lbl_8032b258[wp->type], &texObj);
    GXLoadTexObj(&texObj, 0);

    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    GXSetNumTexGens(2);
    GXSetTexCoordGen2(0, 1, 4, 30, 0, 125);
    GXSetTexCoordGen2(1, 1, 4, 33, 0, 125);

    GXSetNumTevStages(3);
    GXSetTevOrder(0, 0, 0, 255);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetTevColorIn(0, 15, 15, 15, 8);
    GXSetTevAlphaIn(0, 7, 7, 7, 4);

    GXSetTevOrder(1, 1, 0, 255);
    GXSetTevColorOp(1, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
    GXSetTevColorIn(1, 0, 8, 2, 15);
    GXSetTevAlphaIn(1, 0, 4, 1, 7);
    {
        GXColor c = {0x80, 0x80, 0x80, 0x80};
        GXSetTevColor(1, c);
    }

    GXSetTevOrder(2, 255, 255, 4);
    GXSetTevColorOp(2, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(2, 0, 0, 0, 1, 0);
    GXSetTevColorIn(2, 15, 0, 10, 15);
    GXSetTevAlphaIn(2, 7, 0, 5, 7);

    GXSetCullMode(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(13, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 13, 1, 4, 0);

    PSMTXScale(baseMtx, 1.0f / 14.0f, 1.0f, 1.0f);
    PSMTXTrans(tmpMtx, (f32)wp->texFrame0, 0.0f, 0.0f);
    PSMTXConcat(baseMtx, tmpMtx, baseMtx);
    GXLoadTexMtxImm(baseMtx, 30, 1);

    PSMTXScale(baseMtx, 1.0f / 14.0f, 1.0f, 1.0f);
    PSMTXTrans(tmpMtx, (f32)wp->texFrame1, 0.0f, 0.0f);
    PSMTXConcat(baseMtx, tmpMtx, baseMtx);
    GXLoadTexMtxImm(baseMtx, 33, 1);

    GXLoadPosMtxImm(posMtx, 0);
    {
        GXColor c = {0x00, 0x00, 0x00, 0x60};
        GXSetChanMatColor(4, c);
    }
    GXBegin(0x80, 0, 4);
    GX_FIFO_F32 = -6.0f;
    GX_FIFO_F32 = 6.0f;
    GX_FIFO_F32 = 0.0f;
    GX_FIFO_F32 = 0.0f;
    GX_FIFO_F32 = 0.0f;

    GX_FIFO_F32 = 10.0f;
    GX_FIFO_F32 = 6.0f;
    GX_FIFO_F32 = 0.0f;
    GX_FIFO_F32 = 1.0f;
    GX_FIFO_F32 = 0.0f;

    GX_FIFO_F32 = 10.0f;
    GX_FIFO_F32 = -10.0f;
    GX_FIFO_F32 = 0.0f;
    GX_FIFO_F32 = 1.0f;
    GX_FIFO_F32 = 1.0f;

    GX_FIFO_F32 = -6.0f;
    GX_FIFO_F32 = -10.0f;
    GX_FIFO_F32 = 0.0f;
    GX_FIFO_F32 = 0.0f;
    GX_FIFO_F32 = 1.0f;

    {
        GXColor c = {0xFF, 0xFF, 0xFF, 0xFF};
        GXSetChanMatColor(4, c);
    }
    GXBegin(0x80, 0, 4);
    GX_FIFO_F32 = -8.0f;
    GX_FIFO_F32 = 8.0f;
    GX_FIFO_F32 = 0.0f;
    GX_FIFO_F32 = 0.0f;
    GX_FIFO_F32 = 0.0f;

    GX_FIFO_F32 = 8.0f;
    GX_FIFO_F32 = 8.0f;
    GX_FIFO_F32 = 0.0f;
    GX_FIFO_F32 = 1.0f;
    GX_FIFO_F32 = 0.0f;

    GX_FIFO_F32 = 8.0f;
    GX_FIFO_F32 = -8.0f;
    GX_FIFO_F32 = 0.0f;
    GX_FIFO_F32 = 1.0f;
    GX_FIFO_F32 = 1.0f;

    GX_FIFO_F32 = -8.0f;
    GX_FIFO_F32 = -8.0f;
    GX_FIFO_F32 = 0.0f;
    GX_FIFO_F32 = 0.0f;
    GX_FIFO_F32 = 1.0f;
}
