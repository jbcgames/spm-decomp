#include <common.h>

typedef f32 Mtx34[3][4];

typedef struct {
    u8 r, g, b, a;
} GXColor;

typedef struct {
    u32 pad[8];
} GXTexObj;

typedef struct {
    u8 pad00[0x54];
    Mtx34 viewMtx;
    u8 pad84[0xFC];
    f32 unk180;
} Cam800bc214;

typedef struct {
    u32 unk00;
    f32 x;
    f32 y;
    f32 z;
    f32 unk10;
    f32 scale;
    f32 sx;
    f32 sy;
    u32 unk20;
    s32 u1;
    s32 u2;
} Work800bc214;

typedef struct {
    u8 pad00[0xC];
    Work800bc214 *wp;
} Entry800bc214;

#define GX_FIFO_F32 (*(volatile f32 *)0xCC008000)

extern "C" {
Cam800bc214 *camGetPtr(s32 id);
void effGetTexObj(s32 id, GXTexObj *obj);
void PSMTXTrans(Mtx34 m, f32 x, f32 y, f32 z);
void PSMTXRotRad(Mtx34 m, char axis, f32 rad);
void PSMTXScale(Mtx34 m, f32 x, f32 y, f32 z);
void PSMTXConcat(const Mtx34 a, const Mtx34 b, Mtx34 ab);
void GXLoadTexObj(const GXTexObj *obj, s32 id);
void GXSetNumChans(u8 nChans);
void GXSetChanCtrl(s32 chan, u8 enable, s32 amb_src, s32 mat_src, u32 light_mask, s32 diff_fn, s32 attn_fn);
void GXSetNumTexGens(u8 nTexGens);
void GXSetTexCoordGen2(s32 dst_coord, s32 func, s32 src_param, u32 mtx, u8 normalize, u32 pt_texmtx);
void GXSetNumTevStages(u8 nStages);
void GXSetTevOrder(s32 stage, s32 coord, s32 map, s32 color);
void GXSetTevColorOp(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out_reg);
void GXSetTevAlphaOp(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out_reg);
void GXSetTevColorIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
void GXSetTevAlphaIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
void GXSetTevColor(s32 id, GXColor color);
void GXSetCullMode(s32 mode);
void GXClearVtxDesc(void);
void GXSetVtxDesc(s32 attr, s32 type);
void GXSetVtxAttrFmt(s32 vtxfmt, s32 attr, s32 cnt, s32 type, u8 frac);
void GXLoadTexMtxImm(const Mtx34 mtx, u32 id, s32 type);
void GXLoadPosMtxImm(const Mtx34 mtx, u32 id);
void GXSetChanMatColor(s32 chan, GXColor mat_color);
void GXBegin(u8 type, u8 vtxfmt, u16 nverts);

void func_800bc214(s32 camId, Entry800bc214 *eff);
}

void func_800bc214(s32 camId, Entry800bc214 *eff) {
    Work800bc214 *wp = eff->wp;
    Cam800bc214 *cam = camGetPtr(camId);
    Mtx34 mtx1;
    Mtx34 mtx2;
    Mtx34 mtx3;
    Mtx34 texMtx1;
    Mtx34 texMtx2;
    GXTexObj texObj;

    PSMTXTrans(mtx1, wp->x, wp->y, wp->z);
    PSMTXRotRad(mtx2, 'y', 0.0174532924f * -camGetPtr(camId)->unk180);
    PSMTXConcat(mtx1, mtx2, mtx1);
    PSMTXScale(mtx2, wp->scale, wp->scale, 1.0f);
    PSMTXConcat(mtx1, mtx2, mtx1);
    PSMTXConcat(cam->viewMtx, mtx1, mtx1);

    PSMTXTrans(mtx2, 0.0f, 0.0f, 5.0f);
    PSMTXConcat(mtx1, mtx2, mtx3);
    PSMTXScale(mtx2, wp->sx, wp->sy, 1.0f);
    PSMTXConcat(mtx3, mtx2, mtx3);

    effGetTexObj(15, &texObj);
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
    GXColor tevCol = {0x80, 0x80, 0x80, 0x80};
    GXSetTevColor(1, tevCol);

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

    PSMTXScale(texMtx1, 0.0625f, 1.0f, 1.0f);
    PSMTXTrans(texMtx2, (f32)wp->u1, -0.2f, 0.0f);
    PSMTXConcat(texMtx1, texMtx2, texMtx1);
    GXLoadTexMtxImm(texMtx1, 30, 1);

    PSMTXScale(texMtx1, 0.0625f, 1.0f, 1.0f);
    PSMTXTrans(texMtx2, (f32)wp->u2, -0.2f, 0.0f);
    PSMTXConcat(texMtx1, texMtx2, texMtx1);
    GXLoadTexMtxImm(texMtx1, 33, 1);

    GXLoadPosMtxImm(mtx3, 0);

    GXColor shadowCol = {0x00, 0x00, 0x00, 0x60};
    GXSetChanMatColor(4, shadowCol);
    GXBegin(0x80, 0, 4);
    GX_FIFO_F32 = -9.0f; GX_FIFO_F32 = 19.0f; GX_FIFO_F32 = 0.0f; GX_FIFO_F32 = 0.0f; GX_FIFO_F32 = 0.0f;
    GX_FIFO_F32 = 11.0f; GX_FIFO_F32 = 19.0f; GX_FIFO_F32 = 0.0f; GX_FIFO_F32 = 1.0f; GX_FIFO_F32 = 0.0f;
    GX_FIFO_F32 = 11.0f; GX_FIFO_F32 = -1.0f; GX_FIFO_F32 = 0.0f; GX_FIFO_F32 = 1.0f; GX_FIFO_F32 = 1.0f;
    GX_FIFO_F32 = -9.0f; GX_FIFO_F32 = -1.0f; GX_FIFO_F32 = 0.0f; GX_FIFO_F32 = 0.0f; GX_FIFO_F32 = 1.0f;

    GXColor mainCol = {0xff, 0xff, 0xff, 0xff};
    GXSetChanMatColor(4, mainCol);
    GXBegin(0x80, 0, 4);
    GX_FIFO_F32 = -10.0f; GX_FIFO_F32 = 20.0f; GX_FIFO_F32 = 0.0f; GX_FIFO_F32 = 0.0f; GX_FIFO_F32 = 0.0f;
    GX_FIFO_F32 = 10.0f;  GX_FIFO_F32 = 20.0f; GX_FIFO_F32 = 0.0f; GX_FIFO_F32 = 1.0f; GX_FIFO_F32 = 0.0f;
    GX_FIFO_F32 = 10.0f;  GX_FIFO_F32 = 0.0f;  GX_FIFO_F32 = 0.0f; GX_FIFO_F32 = 1.0f; GX_FIFO_F32 = 1.0f;
    GX_FIFO_F32 = -10.0f; GX_FIFO_F32 = 0.0f;  GX_FIFO_F32 = 0.0f; GX_FIFO_F32 = 0.0f; GX_FIFO_F32 = 1.0f;
}
