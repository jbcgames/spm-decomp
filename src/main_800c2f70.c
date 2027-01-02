#include <common.h>
#include <wii/mtx.h>

typedef struct {
    u8 r, g, b, a;
} GXColor;

typedef struct {
    u32 dummy[8];
} GXTexObj;

typedef union {
    u8 u8v;
    f32 f32v;
} GXWGFifo_t;

#define GXWGFifo (*(volatile GXWGFifo_t *)0xCC008000)

extern "C" {
void * camGetPtr(s32 camId);
void effGetTexObj(s32 id, GXTexObj * obj);
void mapGetBlend(GXColor * color);

void GXSetBlendMode(s32 type, s32 src_factor, s32 dst_factor, s32 op);
void GXSetZCompLoc(s32 before_tex);
void GXSetAlphaCompare(s32 comp0, u8 ref0, s32 op, s32 comp1, u8 ref1);
void GXSetZMode(s32 compare_enable, s32 func, s32 update_enable);
void GXLoadTexObj(GXTexObj * obj, s32 id);
void GXSetNumChans(u8 nChans);
void GXSetChanCtrl(s32 chan, s32 enable, s32 amb_src, s32 mat_src, u32 light_mask, s32 diff_fn, s32 attn_fn);
void GXSetNumTexGens(u8 nTexGens);
void GXSetTexCoordGen2(s32 dst_coord, s32 func, s32 src_param, u32 mtx, s32 normalize, u32 pt_texmtx);
void GXLoadTexMtxImm(Mtx34 mtx, u32 id, s32 type);
void GXLoadPosMtxImm(Mtx34 mtx, u32 pnidx);
void GXSetCurrentMtx(u32 id);
void GXClearVtxDesc(void);
void GXSetVtxDesc(s32 attr, s32 type);
void GXSetVtxAttrFmt(s32 vtxfmt, s32 attr, s32 cnt, s32 type, u8 frac);
void GXSetNumTevStages(u8 nStages);
void GXSetTevOrder(s32 stage, s32 coord, s32 map, s32 color);
void GXSetTevColorOp(s32 stage, s32 op, s32 bias, s32 scale, s32 clamp, s32 out_reg);
void GXSetTevAlphaOp(s32 stage, s32 op, s32 bias, s32 scale, s32 clamp, s32 out_reg);
void GXSetTevColorIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
void GXSetTevAlphaIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
void GXSetTevColor(s32 id, GXColor color);
void GXSetTevKAlphaSel(s32 stage, s32 sel);
void GXSetTevKColorSel(s32 stage, s32 sel);
void GXSetTevKColor(s32 id, GXColor color);
void GXSetCullMode(s32 mode);
void GXBegin(u8 type, s32 vtxfmt, u16 nverts);
void GXSetChanMatColor(s32 chan, GXColor mat_color);
void GXSetTevOp(s32 id, s32 mode);

void func_800c2f70(s32 camId, void * eff);
}

typedef struct {
    u8 pad0[0x4];
    f32 x;       // 0x04
    f32 y;       // 0x08
    f32 z;       // 0x0c
    u8 alpha;    // 0x10
    u8 pad11[0xb];
    f32 scale;   // 0x1c
    s32 texX0;   // 0x20
    s32 texX1;   // 0x24
    u8 pad28[0x4];
    s32 texDiv;  // 0x2c
    s32 tevA;    // 0x30
    u8 pad34[0x8];
    f32 glowScale; // 0x3c
    f32 sx;      // 0x40
    f32 sy;      // 0x44
    s32 flag48;  // 0x48
} EffFireWork;

static inline void gxPos3f32(f32 x, f32 y, f32 z) {
    GXWGFifo.f32v = x;
    GXWGFifo.f32v = y;
    GXWGFifo.f32v = z;
}

static inline void gxColor4u8(u8 r, u8 g, u8 b, u8 a) {
    GXWGFifo.u8v = r;
    GXWGFifo.u8v = g;
    GXWGFifo.u8v = b;
    GXWGFifo.u8v = a;
}

static inline void gxTex2f32(f32 s, f32 t) {
    GXWGFifo.f32v = s;
    GXWGFifo.f32v = t;
}

void func_800c2f70(s32 camId, void * eff) {
    EffFireWork * work = *(EffFireWork **)((u8 *)eff + 0xc);
    u8 * cam = (u8 *)camGetPtr(camId);
    Mtx34 transMtx;
    Mtx34 scaleMtx;
    Mtx34 rotMtx;
    Mtx34 mtx;
    GXTexObj texObj;
    GXColor blend;
    f32 angle;

    GXSetBlendMode(1, 4, 5, 0);
    GXSetZCompLoc(1);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetZMode(1, 3, 0);

    effGetTexObj(0x16, &texObj);
    GXLoadTexObj(&texObj, 0);

    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 1, 0, 0, 2);
    GXSetNumTexGens(2);
    GXSetTexCoordGen2(0, 1, 4, 0x1e, 0, 0x7d);
    GXSetTexCoordGen2(1, 1, 4, 0x21, 0, 0x7d);

    PSMTXScale(scaleMtx, 1.0f / (f32)work->texDiv, 1.0f, 1.0f);
    PSMTXTrans(transMtx, (f32)work->texX0, 0.0f, 0.0f);
    ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(scaleMtx, transMtx, transMtx);
    GXLoadTexMtxImm(transMtx, 0x1e, 1);

    PSMTXScale(scaleMtx, 1.0f / (f32)work->texDiv, 1.0f, 1.0f);
    PSMTXTrans(transMtx, (f32)work->texX1, 0.0f, 0.0f);
    ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(scaleMtx, transMtx, transMtx);
    GXLoadTexMtxImm(transMtx, 0x21, 1);

    PSMTXTrans(transMtx, work->x, work->y, work->z);
    if (work->flag48 != 0) {
        angle = 0.0f;
    } else {
        angle = -*(f32 *)((u8 *)camGetPtr(camId) + 0x180);
    }
    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(rotMtx, 'y', 0.0174532924f * angle);
    PSMTXScale(scaleMtx, work->scale * work->sx, work->scale * work->sy, work->scale);
    ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(transMtx, rotMtx, mtx);
    ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(mtx, scaleMtx, mtx);
    ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(*(Mtx34 *)(cam + 0x54), mtx, mtx);
    GXLoadPosMtxImm(mtx, 0);
    GXSetCurrentMtx(0);

    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(11, 1);
    GXSetVtxDesc(13, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 11, 1, 5, 0);
    GXSetVtxAttrFmt(0, 13, 1, 4, 0);

    GXSetNumTevStages(3);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetTevColorIn(0, 4, 2, 10, 15);
    GXSetTevAlphaIn(0, 7, 7, 7, 4);
    GXSetTevColor(1, (GXColor){ 0xff, 0xcd, 0x15, 0xff });
    GXSetTevColor(2, (GXColor){ 0xff, 0x51, 0x00, 0xff });

    GXSetTevOrder(1, 1, 0, 0xff);
    GXSetTevColorOp(1, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
    GXSetTevColorIn(1, 15, 15, 15, 0);
    GXSetTevAlphaIn(1, 0, 4, 3, 7);
    GXSetTevColor(3, (GXColor){ (u8)work->tevA, (u8)work->tevA, (u8)work->tevA, (u8)work->tevA });

    GXSetTevOrder(2, 0xff, 0xff, 0xff);
    GXSetTevColorOp(2, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(2, 0, 0, 0, 1, 0);
    GXSetTevColorIn(2, 15, 15, 15, 0);
    GXSetTevAlphaIn(2, 7, 0, 6, 7);
    GXSetTevKAlphaSel(2, 0x1c);
    GXSetTevKColor(0, (GXColor){ 0, 0, 0, work->alpha });

    GXSetTevOrder(3, 0xff, 0xff, 0xff);
    GXSetTevColorOp(3, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(3, 0, 0, 0, 1, 0);
    GXSetTevColorIn(3, 15, 0, 14, 15);
    GXSetTevAlphaIn(3, 7, 0, 6, 7);
    GXSetTevKColorSel(3, 0x0d);
    GXSetTevKAlphaSel(3, 0x1d);

    mapGetBlend(&blend);
    if (blend.a == 0) {
        return;
    }

    GXSetTevKColor(1, blend);
    GXSetNumTevStages(4);
    GXSetCullMode(0);

    GXBegin(0x80, 0, 4);
    {
        f32 w = 24.0f;
        f32 h = 40.0f;
        gxPos3f32(-w / 2.0f, h, 0.0f);
        gxColor4u8(0xff, 0xff, 0xff, 0xff);
        gxTex2f32(0.0f, 0.0f);

        gxPos3f32(w / 2.0f, h, 0.0f);
        gxColor4u8(0xff, 0xff, 0xff, 0xff);
        gxTex2f32(1.0f, 0.0f);

        gxPos3f32(w / 2.0f, 0.0f, 0.0f);
        gxColor4u8(0, 0, 0, 0xff);
        gxTex2f32(1.0f, 1.0f);

        gxPos3f32(-w / 2.0f, 0.0f, 0.0f);
        gxColor4u8(0, 0, 0, 0xff);
        gxTex2f32(0.0f, 1.0f);
    }

    PSMTXTrans(transMtx, 0.0f, 20.0f, 0.0f);
    PSMTXScale(scaleMtx, work->glowScale, work->glowScale, work->glowScale);
    ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(transMtx, scaleMtx, transMtx);
    ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(mtx, transMtx, transMtx);
    GXLoadPosMtxImm(transMtx, 0);
    GXSetCurrentMtx(0);

    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);

    blend.r = (u8)((blend.r * 0xff) / 255);
    blend.g = (u8)((blend.g * 0xea) / 255);
    blend.b = (u8)((blend.b * 0x5d) / 255);
    blend.a = (u8)((f32)blend.a * (0.3f * (f32)work->alpha) / 255.0f);
    GXSetChanMatColor(4, blend);

    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x3c, 0, 0x7d);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(13, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 13, 1, 4, 0);

    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevOp(0, 0);
    GXSetTevColorIn(0, 15, 15, 15, 10);

    effGetTexObj(0x17, &texObj);
    GXLoadTexObj(&texObj, 0);

    GXBegin(0x80, 0, 4);
    {
        f32 s = 32.0f;
        f32 u = 2.0f;
        f32 v = 1.0f;
        gxPos3f32(-s / 2.0f, s / 2.0f, 0.0f);
        gxTex2f32(0.0f, 0.0f);

        gxPos3f32(s / 2.0f, s / 2.0f, 0.0f);
        gxTex2f32(u, 0.0f);

        gxPos3f32(s / 2.0f, -s / 2.0f, 0.0f);
        gxTex2f32(u, v);

        gxPos3f32(-s / 2.0f, -s / 2.0f, 0.0f);
        gxTex2f32(0.0f, v);
    }
}
