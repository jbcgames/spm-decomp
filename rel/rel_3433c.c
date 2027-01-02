#define extLoadRenderMode _unused_extLoadRenderMode
#define extLoadVertex _unused_extLoadVertex
#define extLoadTexture _unused_extLoadTexture
#define extLoadTev _unused_extLoadTev
#define extDraw _unused_extDraw
#define extLoadTextureExit _unused_extLoadTextureExit
#define dispEntry _unused_dispEntry
#define camGetPtr _unused_camGetPtr
#define GXSetCullMode _unused_GXSetCullMode
#define GXSetFog _unused_GXSetFog
#define GXSetNumChans _unused_GXSetNumChans
#define GXSetChanCtrl _unused_GXSetChanCtrl
#define GXSetChanMatColor _unused_GXSetChanMatColor
#define GXSetNumTevStages _unused_GXSetNumTevStages
#define GXSetTevOrder _unused_GXSetTevOrder
#define GXSetTevOp _unused_GXSetTevOp
#define GXSetTevSwapMode _unused_GXSetTevSwapMode
#define GXSetNumTexGens _unused_GXSetNumTexGens
#define GXClearVtxDesc _unused_GXClearVtxDesc
#define GXSetVtxDesc _unused_GXSetVtxDesc
#define GXSetVtxAttrFmt _unused_GXSetVtxAttrFmt
#define PSMTXTrans _unused_PSMTXTrans
#define PSMTXScale _unused_PSMTXScale
#define PSMTXRotRad _unused_PSMTXRotRad
#define PSMTXConcat _unused_PSMTXConcat
#define GXLoadPosMtxImm _unused_GXLoadPosMtxImm
#define GXSetCurrentMtx _unused_GXSetCurrentMtx
#define GXSetLineWidth _unused_GXSetLineWidth
#define GXBegin _unused_GXBegin
#define sin _unused_sin
#define __memAlloc _unused___memAlloc
#define memset _unused_memset
#define gp _unused_gp

#include <common.h>
#include <spm/evtmgr.h>

#undef extLoadRenderMode
#undef extLoadVertex
#undef extLoadTexture
#undef extLoadTev
#undef extDraw
#undef extLoadTextureExit
#undef dispEntry
#undef camGetPtr
#undef GXSetCullMode
#undef GXSetFog
#undef GXSetNumChans
#undef GXSetChanCtrl
#undef GXSetChanMatColor
#undef GXSetNumTevStages
#undef GXSetTevOrder
#undef GXSetTevOp
#undef GXSetTevSwapMode
#undef GXSetNumTexGens
#undef GXClearVtxDesc
#undef GXSetVtxDesc
#undef GXSetVtxAttrFmt
#undef PSMTXTrans
#undef PSMTXScale
#undef PSMTXRotRad
#undef PSMTXConcat
#undef GXLoadPosMtxImm
#undef GXSetCurrentMtx
#undef GXSetLineWidth
#undef GXBegin
#undef sin
#undef __memAlloc
#undef memset
#undef gp

extern "C" {

typedef struct MyGXColor {
    u8 r, g, b, a;
} MyGXColor;

typedef union MyWGPIPE {
    u8 u8;
    f32 f32;
} MyWGPIPE;

#define WGPIPE (*(volatile MyWGPIPE *)0xCC008000)

extern void * lbl_80f657f8;
extern u8 * gp;
extern f32 lbl_80ce97d4[];

extern void extLoadRenderMode(void);
extern void extLoadVertex(void);
extern void extLoadTexture(void);
extern void extLoadTev(void);
extern void extDraw(void);
extern void extLoadTextureExit(void);
extern void dispEntry(s32 camId, s32 mode, f32 order, void (*cb)(void), void * param);
extern u8 * camGetPtr(s32 camId);
extern void GXSetCullMode(s32 mode);
extern void GXSetFog(s32 type, f32 startz, f32 endz, f32 nearz, f32 farz, MyGXColor color);
extern void GXSetNumChans(u8 nChans);
extern void GXSetChanCtrl(s32 chan, u8 enable, s32 amb_src, s32 mat_src, u32 light_mask, s32 diff_fn, s32 attn_fn);
extern void GXSetChanMatColor(s32 chan, MyGXColor mat_color);
extern void GXSetNumTevStages(u8 nStages);
extern void GXSetTevOrder(s32 stage, s32 coord, s32 map, s32 color);
extern void GXSetTevOp(s32 id, s32 mode);
extern void GXSetTevSwapMode(s32 stage, s32 ras_sel, s32 tex_sel);
extern void GXSetNumTexGens(u8 nTexGens);
extern void GXClearVtxDesc(void);
extern void GXSetVtxDesc(s32 attr, s32 type);
extern void GXSetVtxAttrFmt(s32 vtxfmt, s32 attr, s32 cnt, s32 type, u8 frac);
extern void PSMTXTrans(Mtx34 m, f32 x, f32 y, f32 z);
extern void PSMTXScale(Mtx34 m, f32 sx, f32 sy, f32 sz);
extern void PSMTXRotRad(Mtx34 m, char axis, f32 rad);
extern void PSMTXConcat(Mtx34 a, Mtx34 b, Mtx34 ab);
extern void GXLoadPosMtxImm(Mtx34 mtx, u32 id);
extern void GXSetCurrentMtx(u32 id);
extern void GXSetLineWidth(u8 width, s32 texOffsets);
extern void GXBegin(u8 type, s32 vtxfmt, u16 nverts);
extern f64 sin(f64 x);
extern void * __memAlloc(s32 heap, u32 size);
extern void * memset(void * dst, s32 val, u32 size);

void func_80c79c38(void);
void func_80c79c6c(void);
void func_80c79c90(s32 camId, void * param);
void func_80c79f28(s32 camId, void * param);
s32 func_80c7a2dc(void);

void func_80c79c38(void)
{
    extLoadRenderMode();
    extLoadVertex();
    extLoadTexture();
    extLoadTev();
    extDraw();
    extLoadTextureExit();
}

void func_80c79c6c(void)
{
    dispEntry(5, 7, lbl_80ce97d4[7], func_80c79c38, NULL);
}

void func_80c79c90(s32 camId, void * param)
{
    u8 * p = (u8 *)param;
    u8 * cam = camGetPtr(camId);
    if (lbl_80f657f8 == NULL)
    {
        return;
    }

    GXSetCullMode(0);
    MyGXColor fogCol = { 0xff, 0xff, 0xff, 0xff };
    GXSetFog(0, 0.0f, 0.0f, 0.0f, 0.0f, fogCol);
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    MyGXColor matCol = { 0xff, 0xff, 0xff, 0xff };
    GXSetChanMatColor(4, matCol);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0xff, 0xff, 4);
    GXSetTevOp(0, 4);
    GXSetTevSwapMode(0, 0, 0);
    GXSetNumTexGens(0);
    GXSetCullMode(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);

    Mtx34 trans;
    Mtx34 scale;
    Mtx34 rot;
    PSMTXTrans(trans, *(f32 *)(p + 4), *(f32 *)(p + 8), *(f32 *)(p + 12));
    PSMTXScale(scale, *(f32 *)(p + 0x10) * *(f32 *)(p + 0x14), *(f32 *)(p + 0x10) * *(f32 *)(p + 0x18), 1.0f);
    PSMTXRotRad(rot, 'y', 0.017453292f * -*(f32 *)(camGetPtr(camId) + 0x180));
    PSMTXConcat(rot, scale, scale);
    PSMTXConcat(trans, scale, trans);
    PSMTXConcat(*(Mtx34 *)(cam + 0x54), trans, trans);

    GXLoadPosMtxImm(trans, 0);
    GXSetCurrentMtx(0);
    GXSetLineWidth(0x10, 0);
    GXBegin(0xb0, 0, 5);
    WGPIPE.f32 = -0.5f; WGPIPE.f32 = 0.0f; WGPIPE.f32 = 0.0f;
    WGPIPE.f32 = -0.5f; WGPIPE.f32 = 1.0f; WGPIPE.f32 = 0.0f;
    WGPIPE.f32 =  0.5f; WGPIPE.f32 = 1.0f; WGPIPE.f32 = 0.0f;
    WGPIPE.f32 =  0.5f; WGPIPE.f32 = 0.0f; WGPIPE.f32 = 0.0f;
    WGPIPE.f32 = -0.5f; WGPIPE.f32 = 0.0f; WGPIPE.f32 = 0.0f;
}

void func_80c79f28(s32 camId, void * param)
{
    u8 * p = (u8 *)param;
    u8 * cam = camGetPtr(camId);
    if (lbl_80f657f8 == NULL)
    {
        return;
    }

    GXSetCullMode(0);
    MyGXColor fogCol = { 0xff, 0xff, 0xff, 0xff };
    GXSetFog(0, 0.0f, 0.0f, 0.0f, 0.0f, fogCol);
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 1, 0, 0, 2);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0xff, 0xff, 4);
    GXSetTevOp(0, 4);
    GXSetTevSwapMode(0, 0, 0);
    GXSetNumTexGens(0);
    GXSetCullMode(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xb, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xb, 1, 5, 0);

    Mtx34 trans;
    Mtx34 scale;
    Mtx34 rot;
    PSMTXTrans(trans, *(f32 *)(p + 4), *(f32 *)(p + 8), *(f32 *)(p + 12));
    PSMTXScale(scale, *(f32 *)(p + 0x10) * *(f32 *)(p + 0x14), *(f32 *)(p + 0x10) * *(f32 *)(p + 0x18), 1.0f);
    PSMTXRotRad(rot, 'y', 0.017453292f * -*(f32 *)(camGetPtr(camId) + 0x180));
    PSMTXConcat(rot, scale, scale);
    PSMTXConcat(trans, scale, trans);
    PSMTXConcat(*(Mtx34 *)(cam + 0x54), trans, trans);

    GXLoadPosMtxImm(trans, 0);
    GXSetCurrentMtx(0);

    f32 s1 = (f32)sin(3.141592f * (f32)(*(u32 *)(gp + 0x14) * 4) / 180.0f);
    s32 a1 = 100 + (s32)(100.0f * s1);
    f32 s2 = (f32)sin(3.141592f * (f32)(*(u32 *)(gp + 0x14) * 5) / 180.0f);
    s32 a2 = 100 + (s32)(100.0f * s2);
    f32 s3 = (f32)sin(3.141592f * (f32)(*(u32 *)(gp + 0x14) * 6) / 180.0f);
    s32 a3 = 100 + (s32)(100.0f * s3);

    GXBegin(0x80, 0, 4);
    WGPIPE.f32 = -0.5f; WGPIPE.f32 = 0.0f; WGPIPE.f32 = -1.0f;
    WGPIPE.u8 = 0xf0; WGPIPE.u8 = 0xf0; WGPIPE.u8 = 0x64; WGPIPE.u8 = (u8)a1;
    WGPIPE.f32 = -0.5f; WGPIPE.f32 = 1.0f; WGPIPE.f32 = -1.0f;
    WGPIPE.u8 = 0xff; WGPIPE.u8 = 0xff; WGPIPE.u8 = 0xff; WGPIPE.u8 = (u8)a2;
    WGPIPE.f32 =  0.5f; WGPIPE.f32 = 1.0f; WGPIPE.f32 = -1.0f;
    WGPIPE.u8 = 0xff; WGPIPE.u8 = 0xff; WGPIPE.u8 = 0xff; WGPIPE.u8 = (u8)a3;
    WGPIPE.f32 =  0.5f; WGPIPE.f32 = 0.0f; WGPIPE.f32 = -1.0f;
    WGPIPE.u8 = 0xff; WGPIPE.u8 = 0xff; WGPIPE.u8 = 0xff; WGPIPE.u8 = (u8)a2;
}

s32 func_80c7a2dc(void)
{
    lbl_80f657f8 = __memAlloc(1, 0x1c);
    memset(lbl_80f657f8, 0, 0x1c);
    return 2;
}

}
