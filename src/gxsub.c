#include <common.h>
#include <msl/math.h>

#define PSMTXConcat _hdr_PSMTXConcat
#include <wii/mtx.h>
#undef PSMTXConcat

#define GXSetFog _hdr_GXSetFog
#define GXSetChanMatColor _hdr_GXSetChanMatColor
#define GXSetTexCoordGen2 _hdr_GXSetTexCoordGen2
#define GXInitTexObjLOD _hdr_GXInitTexObjLOD
#define GXLoadTexObj _hdr_GXLoadTexObj
#define GXGetTexObjWidth _hdr_GXGetTexObjWidth
#define GXGetTexObjHeight _hdr_GXGetTexObjHeight
#define GXLoadTexMtxImm _hdr_GXLoadTexMtxImm
#define GXSetLineWidth _hdr_GXSetLineWidth
#define GXDrawSphere _hdr_GXDrawSphere
#include <wii/gx.h>
#undef GXSetFog
#undef GXSetChanMatColor
#undef GXSetTexCoordGen2
#undef GXInitTexObjLOD
#undef GXLoadTexObj
#undef GXGetTexObjWidth
#undef GXGetTexObjHeight
#undef GXLoadTexMtxImm
#undef GXSetLineWidth
#undef GXDrawSphere

#include <wii/tpl.h>
#include <spm/camdrv.h>

#define gxsubDrawLine _hdr_gxsubDrawLine
#include <spm/gxsub.h>
#undef gxsubDrawLine

extern "C" {

void PSMTXConcat(const Mtx34 a, const Mtx34 b, Mtx34 ab);
void GXSetFog(s32 type, f32 startz, f32 endz, f32 nearz, f32 farz, GXColor color);
void GXSetChanMatColor(s32 chan, GXColor mat_color);
void GXSetTexCoordGen2(s32 dst_coord, s32 func, s32 src_param, u32 mtx, s32 normalize, u32 postmtx);
void GXInitTexObjLOD(GXTexObj * obj, s32 min_filt, s32 mag_filt, f32 min_lod, f32 max_lod, f32 lod_bias, s32 bias_clamp, s32 do_edge_lod, s32 max_aniso);
void GXLoadTexObj(const GXTexObj * obj, s32 id);
u16 GXGetTexObjWidth(const GXTexObj * obj);
u16 GXGetTexObjHeight(const GXTexObj * obj);
void GXLoadTexMtxImm(const Mtx34 mtx, u32 id, s32 type);
void GXSetLineWidth(u32 width, s32 tex_offsets);
void GXDrawSphere(u8 numMajor, u8 numMinor);

void gxsubDrawLine(Vec3 * start, Vec3 * end, u32 thickness, const GXColor * colour);

typedef struct
{
    /* 0x0 */ TPLHeader * tpl;
    /* 0x4 */ CamEntry * cam;
    /* 0x8 */ bool filter;
    /* 0x9 */ bool texAlpha;
} GxsubWork;

extern GxsubWork * lbl_805ae138;
extern u8 lbl_8042a3e0[32];

typedef union
{
    u8 u8;
    u16 u16;
    u32 u32;
    s8 s8;
    s16 s16;
    s32 s32;
    f32 f32;
} PPCWGPipe;

static volatile PPCWGPipe * const sWG = (volatile PPCWGPipe *) 0xCC008000;

static inline void GXPosition3f32(const f32 x, const f32 y, const f32 z)
{
    sWG->f32 = x;
    sWG->f32 = y;
    sWG->f32 = z;
}

static inline void GXTexCoord2f32(const f32 s, const f32 t)
{
    sWG->f32 = s;
    sWG->f32 = t;
}

static inline void GXTexCoord2s16(const s16 s, const s16 t)
{
    sWG->s16 = s;
    sWG->s16 = t;
}

static inline void GXColor4u8(const u8 r, const u8 g, const u8 b, const u8 a)
{
    sWG->u8 = r;
    sWG->u8 = g;
    sWG->u8 = b;
    sWG->u8 = a;
}

void gxsubInit_Tpl(TPLHeader * tpl)
{
    lbl_805ae138->tpl = tpl;
    lbl_805ae138->cam = camGetPtr(CAM_ID_2D);
    lbl_805ae138->filter = false;
    lbl_805ae138->texAlpha = false;
    GXSetCullMode(0);
    GXColor fogColor = { 0xFF, 0xFF, 0xFF, 0xFF };
    GXSetFog(0, 0.0f, 0.0f, 0.0f, 0.0f, fogColor);
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevOp(0, 0);
    GXSetTevSwapMode(0, 0, 0);
    GXSetCullMode(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(13, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 13, 1, 4, 0);
}

void gxsubDrawTextureMtx(u32 texId, Mtx34 mtx, const GXColor * colour)
{
    GXTexObj texObj;
    Mtx34 scaleMtx;
    Mtx34 mvMtx;
    f32 w;
    f32 h;

    if (colour->a != 0xFF || lbl_805ae138->texAlpha != false)
    {
        GXSetBlendMode(1, 4, 5, 0);
        GXSetZCompLoc(1);
        GXSetAlphaCompare(7, 0, 0, 7, 0);
        GXSetZMode(0, 7, 0);
    }
    else
    {
        GXSetBlendMode(0, 4, 5, 0);
        GXSetZCompLoc(0);
        GXSetAlphaCompare(6, 0x80, 1, 0, 0);
        GXSetZMode(0, 7, 0);
    }

    TPLGetGXTexObjFromPalette(lbl_805ae138->tpl, &texObj, texId);
    if (lbl_805ae138->filter != false)
    {
        GXInitTexObjLOD(&texObj, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    }
    else
    {
        GXInitTexObjLOD(&texObj, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    }
    GXLoadTexObj(&texObj, 0);
    GXSetChanMatColor(4, *colour);

    w = (f32) GXGetTexObjWidth(&texObj);
    h = (f32) GXGetTexObjHeight(&texObj);

    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    PSMTXScale(scaleMtx, w, h, 1.0f);
    PSMTXConcat(mtx, scaleMtx, mvMtx);
    PSMTXConcat(lbl_805ae138->cam->viewMtx, mvMtx, mvMtx);
    GXLoadPosMtxImm(mvMtx, 0);
    GXSetCurrentMtx(0);
    GXBegin(0x80, 0, 4);
    GXPosition3f32(-0.5f, -0.5f, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(0.5f, -0.5f, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(0.5f, 0.5f, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(-0.5f, 0.5f, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXEnd();

    lbl_805ae138->texAlpha = false;
}

void gxsubDrawTexture(u32 texId, f32 x, f32 y, f32 width, f32 height, const GXColor * colour)
{
    f32 zero = 0.0f;
    GXTexObj texObj;
    Mtx34 texMtx;
    f32 w;
    f32 h;

    if (zero == width || zero == height)
    {
        return;
    }

    if (colour->a != 0xFF || lbl_805ae138->texAlpha != false)
    {
        GXSetBlendMode(1, 4, 5, 0);
        GXSetZCompLoc(1);
        GXSetAlphaCompare(7, 0, 0, 7, 0);
        GXSetZMode(0, 7, 0);
    }
    else
    {
        GXSetBlendMode(0, 4, 5, 0);
        GXSetZCompLoc(0);
        GXSetAlphaCompare(6, 0x80, 1, 0, 0);
        GXSetZMode(0, 7, 0);
    }

    TPLGetGXTexObjFromPalette(lbl_805ae138->tpl, &texObj, texId);
    if (lbl_805ae138->filter != false)
    {
        GXInitTexObjLOD(&texObj, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    }
    else
    {
        GXInitTexObjLOD(&texObj, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    }
    GXLoadTexObj(&texObj, 0);
    GXSetChanMatColor(4, *colour);

    w = (f32) GXGetTexObjWidth(&texObj);
    h = (f32) GXGetTexObjHeight(&texObj);

    GXSetNumTexGens(1);
    PSMTXScale(texMtx, fabsf(width) / w, fabsf(height) / h, 1.0f);
    GXLoadTexMtxImm(texMtx, 0x1E, 1);
    GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
    GXLoadPosMtxImm(lbl_805ae138->cam->viewMtx, 0);
    GXSetCurrentMtx(0);
    GXBegin(0x80, 0, 4);
    GXPosition3f32(x, y - height, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(x + width, y - height, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(x + width, y, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(x, y, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXEnd();

    lbl_805ae138->texAlpha = false;
}

f32 gxsubGetTexWidth(u32 texId)
{
    GXTexObj texObj;
    TPLGetGXTexObjFromPalette(lbl_805ae138->tpl, &texObj, texId);
    return (f32) GXGetTexObjWidth(&texObj);
}

f32 gxsubGetTexHeight(u32 texId)
{
    GXTexObj texObj;
    TPLGetGXTexObjFromPalette(lbl_805ae138->tpl, &texObj, texId);
    return (f32) GXGetTexObjHeight(&texObj);
}

void gxsubEnableTexAlpha()
{
    lbl_805ae138->texAlpha = true;
}

void gxsubInit()
{
    lbl_805ae138->tpl = NULL;
    lbl_805ae138->cam = camGetPtr(CAM_ID_2D);
    GXSetCullMode(0);
    GXColor fogColor = { 0xFF, 0xFF, 0xFF, 0xFF };
    GXSetFog(0, 0.0f, 0.0f, 0.0f, 0.0f, fogColor);
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0xFF, 0xFF, 4);
    GXSetTevOp(0, 4);
    GXSetTevSwapMode(0, 0, 0);
    GXSetNumTexGens(0);
    GXSetCullMode(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
}

void gxsubInit_Cam(CamEntry * camera)
{
    gxsubInit();
    lbl_805ae138->cam = camera;
}

void gxsubInit_Colour()
{
    lbl_805ae138->tpl = NULL;
    lbl_805ae138->cam = camGetPtr(CAM_ID_2D);
    GXSetCullMode(0);
    GXColor fogColor = { 0xFF, 0xFF, 0xFF, 0xFF };
    GXSetFog(0, 0.0f, 0.0f, 0.0f, 0.0f, fogColor);
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 1, 0, 0, 2);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0xFF, 0xFF, 4);
    GXSetTevOp(0, 4);
    GXSetTevSwapMode(0, 0, 0);
    GXSetNumTexGens(0);
    GXSetCullMode(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(11, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 11, 1, 5, 0);
}

void gxsubDrawQuad(f32 x, f32 y, f32 width, f32 height, const GXColor * colour)
{
    f32 zero = 0.0f;
    if (zero == width || zero == height)
    {
        return;
    }

    if (colour->a != 0xFF)
    {
        GXSetBlendMode(1, 4, 5, 0);
        GXSetZCompLoc(1);
        GXSetAlphaCompare(7, 0, 0, 7, 0);
        GXSetZMode(0, 7, 0);
    }
    else
    {
        GXSetBlendMode(0, 4, 5, 0);
        GXSetZCompLoc(0);
        GXSetAlphaCompare(6, 0x80, 1, 0, 0);
        GXSetZMode(0, 7, 0);
    }

    GXSetChanMatColor(4, *colour);
    GXLoadPosMtxImm(lbl_805ae138->cam->viewMtx, 0);
    GXSetCurrentMtx(0);
    GXBegin(0x80, 0, 4);
    GXPosition3f32(x, y - height, 0.0f);
    GXPosition3f32(x + width, y - height, 0.0f);
    GXPosition3f32(x + width, y, 0.0f);
    GXPosition3f32(x, y, 0.0f);
    GXEnd();
}

void gxsubDrawQuadMtx(Mtx34 mtx, f32 width, f32 height, const GXColor * colour)
{
    f32 zero = 0.0f;
    Mtx34 mvMtx;

    if (zero == width || zero == height)
    {
        return;
    }

    if (colour->a != 0xFF)
    {
        GXSetBlendMode(1, 4, 5, 0);
        GXSetZCompLoc(1);
        GXSetAlphaCompare(7, 0, 0, 7, 0);
        GXSetZMode(0, 7, 0);
    }
    else
    {
        GXSetBlendMode(0, 4, 5, 0);
        GXSetZCompLoc(0);
        GXSetAlphaCompare(6, 0x80, 1, 0, 0);
        GXSetZMode(0, 7, 0);
    }

    GXSetChanMatColor(4, *colour);
    PSMTXConcat(lbl_805ae138->cam->viewMtx, mtx, mvMtx);
    GXLoadPosMtxImm(mvMtx, 0);
    GXSetCurrentMtx(0);
    GXBegin(0x80, 0, 4);
    GXPosition3f32(-width / 2.0f, -height / 2.0f, 0.0f);
    GXPosition3f32(width / 2.0f, -height / 2.0f, 0.0f);
    GXPosition3f32(width / 2.0f, height / 2.0f, 0.0f);
    GXPosition3f32(-width / 2.0f, height / 2.0f, 0.0f);
    GXEnd();
}

void gxsubDrawQuadGradient(f32 x, f32 y, f32 width, f32 height, GXColor * __restrict startColour, GXColor * __restrict endColour)
{
    f32 zero = 0.0f;
    if (zero == width || zero == height)
    {
        return;
    }

    if (startColour->a != 0xFF || endColour->a != 0xFF)
    {
        GXSetBlendMode(1, 4, 5, 0);
        GXSetZCompLoc(1);
        GXSetAlphaCompare(7, 0, 0, 7, 0);
        GXSetZMode(0, 7, 0);
    }
    else
    {
        GXSetBlendMode(0, 4, 5, 0);
        GXSetZCompLoc(0);
        GXSetAlphaCompare(6, 0x80, 1, 0, 0);
        GXSetZMode(0, 7, 0);
    }

    GXLoadPosMtxImm(lbl_805ae138->cam->viewMtx, 0);
    GXSetCurrentMtx(0);
    GXBegin(0x80, 0, 4);
    GXPosition3f32(x, y - height, 0.0f);
    GXColor4u8(endColour->r, endColour->g, endColour->b, endColour->a);
    GXPosition3f32(x + width, y - height, 0.0f);
    GXColor4u8(endColour->r, endColour->g, endColour->b, endColour->a);
    GXPosition3f32(x + width, y, 0.0f);
    GXColor4u8(startColour->r, startColour->g, startColour->b, startColour->a);
    GXPosition3f32(x, y, 0.0f);
    GXColor4u8(startColour->r, startColour->g, startColour->b, startColour->a);
    GXEnd();
}

void gxsubDrawLineSquare(f32 x, f32 y, f32 width, f32 height, u32 thickness, const GXColor * colour)
{
    f32 zero = 0.0f;
    if (zero == width || zero == height)
    {
        return;
    }

    if (colour->a != 0xFF)
    {
        GXSetBlendMode(1, 4, 5, 0);
        GXSetZCompLoc(1);
        GXSetAlphaCompare(7, 0, 0, 7, 0);
        GXSetZMode(0, 7, 0);
    }
    else
    {
        GXSetBlendMode(0, 4, 5, 0);
        GXSetZCompLoc(0);
        GXSetAlphaCompare(6, 0x80, 1, 0, 0);
        GXSetZMode(0, 7, 0);
    }

    GXSetChanMatColor(4, *colour);
    GXSetLineWidth(thickness, 0);
    GXLoadPosMtxImm(lbl_805ae138->cam->viewMtx, 0);
    GXSetCurrentMtx(0);
    GXBegin(0xB0, 0, 5);
    GXPosition3f32(x, y - height, 0.0f);
    GXPosition3f32(x + width, y - height, 0.0f);
    GXPosition3f32(x + width, y, 0.0f);
    GXPosition3f32(x, y, 0.0f);
    GXPosition3f32(x, y - height, 0.0f);
    GXEnd();
}

void gxsubDrawLineSquareMtx(Mtx34 mtx, f32 width, f32 height, u32 thickness, const GXColor * colour)
{
    f32 zero = 0.0f;
    Mtx34 mvMtx;

    if (zero == width || zero == height)
    {
        return;
    }

    if (colour->a != 0xFF)
    {
        GXSetBlendMode(1, 4, 5, 0);
        GXSetZCompLoc(1);
        GXSetAlphaCompare(7, 0, 0, 7, 0);
        GXSetZMode(1, 3, 0);
    }
    else
    {
        GXSetBlendMode(0, 4, 5, 0);
        GXSetZCompLoc(0);
        GXSetAlphaCompare(6, 0x80, 1, 0, 0);
        if (camCheck3d(CAM_ID_3D))
        {
            GXSetZMode(1, 3, 1);
        }
        else
        {
            GXSetZMode(0, 7, 0);
        }
    }

    GXSetChanMatColor(4, *colour);
    GXSetLineWidth(thickness, 0);
    PSMTXConcat(lbl_805ae138->cam->viewMtx, mtx, mvMtx);
    GXLoadPosMtxImm(mvMtx, 0);
    GXSetCurrentMtx(0);
    GXBegin(0xB0, 0, 5);
    GXPosition3f32(-width / 2.0f, -height / 2.0f, 0.0f);
    GXPosition3f32(width / 2.0f, -height / 2.0f, 0.0f);
    GXPosition3f32(width / 2.0f, height / 2.0f, 0.0f);
    GXPosition3f32(-width / 2.0f, height / 2.0f, 0.0f);
    GXPosition3f32(-width / 2.0f, -height / 2.0f, 0.0f);
    GXEnd();
}

void gxsubDrawDottedLine(Mtx34 mtx, f32 width, f32 height, u32 thickness, const GXColor * colour)
{
    GXTexObj texObj;
    Mtx34 texMtx;
    Mtx34 mvMtx;
    CamEntry * cam;

    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
    GXSetNumTevStages(1);
    GXSetTevOp(0, 0);
    GXSetTevOrder(0, 0, 0, 4);
    GXInitTexObj(&texObj, lbl_8042a3e0, 8, 8, 0, 1, 1, 0);
    GXInitTexObjLOD(&texObj, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    GXLoadTexObj(&texObj, 0);

    if (colour->a != 0xFF)
    {
        GXSetBlendMode(1, 4, 5, 7);
        GXSetZCompLoc(1);
        GXSetAlphaCompare(7, 0, 0, 7, 0);
        GXSetZMode(1, 3, 0);
    }
    else
    {
        GXSetBlendMode(0, 4, 5, 0);
        GXSetZCompLoc(0);
        GXSetAlphaCompare(6, 0x80, 1, 0, 0);
        if (camCheck3d(CAM_ID_3D))
        {
            GXSetZMode(1, 3, 1);
        }
        else
        {
            GXSetZMode(0, 7, 0);
        }
    }

    GXSetCullMode(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(13, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 13, 1, 3, 0);
    GXSetChanMatColor(4, *colour);
    GXSetLineWidth(thickness, 0);
    GXLoadPosMtxImm(lbl_805ae138->cam->viewMtx, 0);
    GXSetCurrentMtx(0);
    PSMTXScale(texMtx, width / 8.0f, 1.0f, 0.0f);
    GXLoadTexMtxImm(texMtx, 0x1E, 1);
    PSMTXConcat(lbl_805ae138->cam->viewMtx, mtx, mvMtx);
    GXLoadPosMtxImm(mvMtx, 0);
    GXSetCurrentMtx(0);

    GXBegin(0xA8, 0, 2);
    GXPosition3f32(-width / 2.0f, -height / 2.0f, 0.0f);
    GXTexCoord2s16(0, 0);
    GXPosition3f32(width / 2.0f, -height / 2.0f, 0.0f);
    GXTexCoord2s16(1, 0);
    GXEnd();

    GXBegin(0xA8, 0, 2);
    GXPosition3f32(width / 2.0f, height / 2.0f, 0.0f);
    GXTexCoord2s16(0, 0);
    GXPosition3f32(-width / 2.0f, height / 2.0f, 0.0f);
    GXTexCoord2s16(1, 0);
    GXEnd();

    PSMTXScale(texMtx, height / 8.0f, 1.0f, 0.0f);
    GXLoadTexMtxImm(texMtx, 0x1E, 1);

    GXBegin(0xA8, 0, 2);
    GXPosition3f32(width / 2.0f, -height / 2.0f, 0.0f);
    GXTexCoord2s16(0, 0);
    GXPosition3f32(width / 2.0f, height / 2.0f, 0.0f);
    GXTexCoord2s16(1, 0);
    GXEnd();

    GXBegin(0xA8, 0, 2);
    GXPosition3f32(-width / 2.0f, height / 2.0f, 0.0f);
    GXTexCoord2s16(0, 0);
    GXPosition3f32(-width / 2.0f, -height / 2.0f, 0.0f);
    GXTexCoord2s16(1, 0);
    GXEnd();

    cam = lbl_805ae138->cam;
    gxsubInit();
    lbl_805ae138->cam = cam;
}

void gxsubDrawLine(Vec3 * start, Vec3 * end, u32 thickness, const GXColor * colour)
{
    if (start->x == end->x && start->y == end->y && start->z == end->z)
    {
        return;
    }

    if (colour->a != 0xFF)
    {
        GXSetBlendMode(1, 4, 5, 0);
        GXSetZCompLoc(1);
        GXSetAlphaCompare(7, 0, 0, 7, 0);
        GXSetZMode(0, 7, 0);
    }
    else
    {
        GXSetBlendMode(0, 4, 5, 0);
        GXSetZCompLoc(0);
        GXSetAlphaCompare(6, 0x80, 1, 0, 0);
        GXSetZMode(0, 7, 0);
    }

    GXSetChanMatColor(4, *colour);
    GXSetLineWidth(thickness, 0);
    GXLoadPosMtxImm(lbl_805ae138->cam->viewMtx, 0);
    GXSetCurrentMtx(0);
    GXBegin(0xA8, 0, 2);
    GXPosition3f32(((const volatile Vec3 *) start)->x, ((const volatile Vec3 *) start)->y, ((const volatile Vec3 *) start)->z);
    GXPosition3f32(((const volatile Vec3 *) end)->x, ((const volatile Vec3 *) end)->y, ((const volatile Vec3 *) end)->z);
    GXEnd();
}

void gxsubDrawSphere(Mtx34 mtx, const GXColor * colour)
{
    Mtx34 mvMtx;

    if (colour->a != 0xFF)
    {
        GXSetBlendMode(1, 4, 5, 0);
        GXSetZCompLoc(1);
        GXSetAlphaCompare(7, 0, 0, 7, 0);
        GXSetZMode(0, 7, 0);
    }
    else
    {
        GXSetBlendMode(0, 4, 5, 0);
        GXSetZCompLoc(0);
        GXSetAlphaCompare(6, 0x80, 1, 0, 0);
        GXSetZMode(0, 7, 0);
    }

    GXSetCullMode(2);
    GXSetChanMatColor(4, *colour);
    PSMTXConcat(lbl_805ae138->cam->viewMtx, mtx, mvMtx);
    GXLoadPosMtxImm(mvMtx, 0);
    GXSetCurrentMtx(0);
    GXDrawSphere(16, 16);
}

}
