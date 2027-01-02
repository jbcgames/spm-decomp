#define PSMTXConcat _unused_PSMTXConcat
#define PSMTXRotRad _unused_PSMTXRotRad
#define GXSetChanMatColor _unused_GXSetChanMatColor
#define GXLoadPosMtxImm _unused_GXLoadPosMtxImm
#define GXSetCurrentMtx _unused_GXSetCurrentMtx
#define GXBegin _unused_GXBegin
#define GXGetTexBufferSize _unused_GXGetTexBufferSize
#define GXSetTexCopySrc _unused_GXSetTexCopySrc
#define GXSetTexCopyDst _unused_GXSetTexCopyDst
#define GXCopyTex _unused_GXCopyTex
#define GXPixModeSync _unused_GXPixModeSync
#define GXSetCullMode _unused_GXSetCullMode
#define GXSetFog _unused_GXSetFog
#define GXSetNumChans _unused_GXSetNumChans
#define GXSetChanCtrl _unused_GXSetChanCtrl
#define GXSetNumTevStages _unused_GXSetNumTevStages
#define GXSetTevOrder _unused_GXSetTevOrder
#define GXSetTevOp _unused_GXSetTevOp
#define GXSetTevSwapMode _unused_GXSetTevSwapMode
#define GXClearVtxDesc _unused_GXClearVtxDesc
#define GXSetVtxDesc _unused_GXSetVtxDesc
#define GXSetVtxAttrFmt _unused_GXSetVtxAttrFmt
#define GXSetBlendMode _unused_GXSetBlendMode
#define GXSetZCompLoc _unused_GXSetZCompLoc
#define GXSetAlphaCompare _unused_GXSetAlphaCompare
#define GXSetZMode _unused_GXSetZMode
#define GXInitTexObj _unused_GXInitTexObj
#define GXLoadTexObj _unused_GXLoadTexObj
#define GXSetNumTexGens _unused_GXSetNumTexGens
#define GXSetTexCoordGen2 _unused_GXSetTexCoordGen2
#define dispEntry _unused_dispEntry
#define gp _unused_gp
#define smartAlloc _unused_smartAlloc

#include <common.h>
#include <spm/dispdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/memory.h>
#include <spm/system.h>

#undef PSMTXConcat
#undef PSMTXRotRad
#undef GXSetChanMatColor
#undef GXLoadPosMtxImm
#undef GXSetCurrentMtx
#undef GXBegin
#undef GXGetTexBufferSize
#undef GXSetTexCopySrc
#undef GXSetTexCopyDst
#undef GXCopyTex
#undef GXPixModeSync
#undef GXSetCullMode
#undef GXSetFog
#undef GXSetNumChans
#undef GXSetChanCtrl
#undef GXSetNumTevStages
#undef GXSetTevOrder
#undef GXSetTevOp
#undef GXSetTevSwapMode
#undef GXClearVtxDesc
#undef GXSetVtxDesc
#undef GXSetVtxAttrFmt
#undef GXSetBlendMode
#undef GXSetZCompLoc
#undef GXSetAlphaCompare
#undef GXSetZMode
#undef GXInitTexObj
#undef GXLoadTexObj
#undef GXSetNumTexGens
#undef GXSetTexCoordGen2
#undef dispEntry
#undef gp
#undef smartAlloc

extern "C" {

extern u8 * gp;
extern void ** lbl_80f65bf0;

extern void * camGetPtr(s32 id);
extern void gxsubInit_Cam(void * cam);
extern void PSMTXConcat(Mtx34 a, Mtx34 b, Mtx34 ab);
extern void PSMTXRotRad(Mtx34 m, char axis, f32 rad);
extern void GXSetChanMatColor(s32 chan, GXColor col);
extern void GXLoadPosMtxImm(Mtx34 mtx, u32 id);
extern void GXSetCurrentMtx(u32 id);
extern void GXBegin(u8 prim, u8 vtxfmt, u16 nverts);
extern u32 GXGetTexBufferSize(u16 w, u16 h, u32 fmt, u8 mipmap, u8 maxLod);
extern void GXSetTexCopySrc(u16 left, u16 top, u16 wd, u16 ht);
extern void GXSetTexCopyDst(u16 wd, u16 ht, u32 fmt, u8 mipmap);
extern void GXCopyTex(void * dest, u8 clear);
extern void GXPixModeSync(void);
extern void GXSetCullMode(s32 mode);
extern void GXSetFog(s32 type, f32 startz, f32 endz, f32 nearz, f32 farz, GXColor col);
extern void GXSetNumChans(u8 nChans);
extern void GXSetChanCtrl(s32 chan, u8 enable, s32 ambSrc, s32 matSrc, u32 lightMask, s32 diffFn, s32 attnFn);
extern void GXSetNumTevStages(u8 nStages);
extern void GXSetTevOrder(s32 stage, s32 coord, s32 map, s32 color);
extern void GXSetTevOp(s32 stage, s32 mode);
extern void GXSetTevSwapMode(s32 stage, s32 rasSel, s32 texSel);
extern void GXClearVtxDesc(void);
extern void GXSetVtxDesc(s32 attr, s32 type);
extern void GXSetVtxAttrFmt(s32 vtxfmt, s32 attr, s32 cnt, s32 type, u8 frac);
extern void GXSetBlendMode(s32 type, s32 src, s32 dst, s32 op);
extern void GXSetZCompLoc(u8 beforeTex);
extern void GXSetAlphaCompare(s32 comp0, u8 ref0, s32 op, s32 comp1, u8 ref1);
extern void GXSetZMode(u8 compareEnable, s32 func, u8 updateEnable);
extern void GXInitTexObj(void * obj, void * img, u16 w, u16 h, s32 fmt, s32 wrapS, s32 wrapT, u8 mipmap);
extern void GXLoadTexObj(void * obj, s32 id);
extern void GXSetNumTexGens(u8 nTexGens);
extern void GXSetTexCoordGen2(s32 dstCoord, s32 func, s32 srcParam, u32 mtx, u8 normalize, u32 postmtx);

extern void dispEntry(s32 camId, s32 renderMode, f32 z, void (*cb)(s32, void *), void * param);
extern void * npcNameToPtr(const char * name);
extern s32 animPoseEntry(const char * name, s32 group);
extern void animPoseSetAnim(s32 id, const char * anim, s32 force);
extern void animPoseMain(s32 id);
extern void animPoseSetFlagF0On(s32 id, u32 flag);
extern void animPoseSetMaterialEvtColor(s32 id, GXColor col);
extern void animPoseDrawMtx(s32 id, Mtx34 mtx, s32 mode, f32 x, f32 y);
extern void ** smartAlloc(u32 size, s32 type);
extern void func_80061a34(void);
extern s32 func_80061a44(void);
extern void func_800ae3dc(s32 a);
extern void func_800b606c(s32 a);

static inline void gxPos3f32(f32 x, f32 y, f32 z)
{
    *(volatile f32 *)0xcc008000 = x;
    *(volatile f32 *)0xcc008000 = y;
    *(volatile f32 *)0xcc008000 = z;
}

static inline void gxTex2f32(f32 s, f32 t)
{
    *(volatile f32 *)0xcc008000 = s;
    *(volatile f32 *)0xcc008000 = t;
}

void func_80ca88cc(s32 camId, void * param);
s32 func_80ca8a04(EvtEntry * entry, bool isFirstCall);
void func_80ca8a94(s32 camId, void * param);
void func_80ca8bd8(s32 camId, void * param);
s32 func_80ca8ef4(EvtEntry * entry, bool isFirstCall);
s32 func_80ca8f5c(EvtEntry * entry, bool isFirstCall);
s32 func_80ca8f80(EvtEntry * entry, bool isFirstCall);
void func_80ca8fc4(s32 camId, void * param);
s32 func_80ca90b8(EvtEntry * entry, bool isFirstCall);

void func_80ca88cc(s32 camId, void * param)
{
    (void)param;
    u8 * cam = (u8 *)camGetPtr(camId);
    s32 alpha = evtGetValue(NULL, (EvtVar)0xfd050f8a);
    Mtx34 mtx;
    PSMTXTrans(mtx, 0.0f, 0.0f, -100.0f);
    gxsubInit_Cam(cam);
    f32 size = 1000.0f;
    GXColor col = { 0, 0, 0, 0 };
    col.a = (u8)alpha;
    GXSetChanMatColor(4, col);
    PSMTXConcat(*(Mtx34 *)(cam + 0x54), mtx, mtx);
    GXLoadPosMtxImm(mtx, 0);
    GXSetCurrentMtx(0);
    GXBegin(0x80, 0, 4);
    gxPos3f32(-size / 2.0f, -size / 2.0f, 0.0f);
    gxPos3f32(size / 2.0f, -size / 2.0f, 0.0f);
    gxPos3f32(size / 2.0f, size / 2.0f, 0.0f);
    gxPos3f32(-size / 2.0f, size / 2.0f, 0.0f);
}

s32 func_80ca8a04(EvtEntry * entry, bool isFirstCall)
{
    (void)entry;
    (void)isFirstCall;
    s32 v = evtGetValue(NULL, (EvtVar)0xfd050f8a);
    if (v == 0xff)
    {
        dispEntry(5, 4, 0.0f, func_80ca88cc, NULL);
    }
    else if (v > 0)
    {
        dispEntry(5, 10, 0.0f, func_80ca88cc, NULL);
    }
    else
    {
        return 0;
    }
    return 0;
}

void func_80ca8a94(s32 camId, void * param)
{
    (void)camId;
    (void)param;
    u8 * npc = (u8 *)npcNameToPtr("book");
    s32 poseId = *(s32 *)(npc + 0x44);
    Mtx34 rotZ;
    Mtx34 rotY;
    PSMTXRotRad(rotY, 'y', 0.017453292f * *(f32 *)(npc + 0xb8));
    PSMTXRotRad(rotZ, 'z', 0.017453292f * *(f32 *)(npc + 0xbc));
    PSMTXConcat(rotY, rotZ, rotZ);
    animPoseDrawMtx(poseId, rotZ, 1, 0.0f, 2.0f);
    animPoseDrawMtx(poseId, rotZ, 2, 0.0f, 2.0f);
    animPoseDrawMtx(poseId, rotZ, 3, 0.0f, 2.0f);
    lbl_80f65bf0 = smartAlloc(GXGetTexBufferSize(0x260, 0x1e0, 6, 0, 0), 3);
    GXSetTexCopySrc(0, 0, 0x260, 0x1e0);
    GXSetTexCopyDst(0x260, 0x1e0, 6, 0);
    GXCopyTex(*lbl_80f65bf0, 1);
    GXPixModeSync();
}

void func_80ca8bd8(s32 camId, void * param)
{
    (void)param;
    u8 * cam = (u8 *)camGetPtr(camId);
    u8 alpha = (u8)evtGetValue(NULL, (EvtVar)0xfd050f85);
    GXSetCullMode(0);
    GXColor fogCol = { 0xff, 0xff, 0xff, 0xff };
    GXSetFog(0, 0.0f, 0.0f, 0.0f, 0.0f, fogCol);
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    GXSetChanMatColor(4, (GXColor){ 0xff, 0xff, 0xff, alpha });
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
    GXSetBlendMode(1, 4, 5, 0);
    GXSetZCompLoc(1);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetZMode(0, 3, 0);
    u8 texObj[0x20];
    GXInitTexObj(texObj, *lbl_80f65bf0, 0x260, 0x1e0, 6, 0, 0, 0);
    GXLoadTexObj(texObj, 0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x3c, 0, 0x7d);
    GXLoadPosMtxImm(*(Mtx34 *)(cam + 0x54), 0);
    GXSetCurrentMtx(0);
    GXBegin(0x80, 0, 4);
    f32 h = (f32)*(u16 *)(gp + 0x1a);
    f32 w = h * *(f32 *)(cam + 0x18c);
    gxPos3f32(-w / 2.0f, -h / 2.0f, 0.0f);
    gxTex2f32(0.0f, 1.0f);
    gxPos3f32(w / 2.0f, -h / 2.0f, 0.0f);
    gxTex2f32(1.0f, 1.0f);
    gxPos3f32(w / 2.0f, h / 2.0f, 0.0f);
    gxTex2f32(1.0f, 0.0f);
    gxPos3f32(-w / 2.0f, h / 2.0f, 0.0f);
    gxTex2f32(0.0f, 0.0f);
}

s32 func_80ca8ef4(EvtEntry * entry, bool isFirstCall)
{
    (void)entry;
    (void)isFirstCall;
    dispEntry(1, 4, 0.0f, func_80ca8a94, NULL);
    dispEntry(11, 4, 1000.0f, func_80ca8bd8, NULL);
    return 0;
}

s32 func_80ca8f5c(EvtEntry * entry, bool isFirstCall)
{
    (void)entry;
    (void)isFirstCall;
    func_80061a34();
    return EVT_RET_CONTINUE;
}

s32 func_80ca8f80(EvtEntry * entry, bool isFirstCall)
{
    (void)entry;
    (void)isFirstCall;
    if (!func_80061a44())
    {
        return 0;
    }
    func_800ae3dc(0);
    func_800b606c(0);
    return EVT_RET_CONTINUE;
}

void func_80ca8fc4(s32 camId, void * param)
{
    (void)camId;
    EvtEntry * entry = (EvtEntry *)param;
    u8 alpha = (u8)evtGetValue(entry, (EvtVar)0xfd050f80);
    GXColor col = { 0xff, 0xff, 0xff, 0 };
    col.a = alpha;
    animPoseSetFlagF0On(*(s32 *)((u8 *)entry + 0x74), 0x2000);
    animPoseSetMaterialEvtColor(*(s32 *)((u8 *)entry + 0x74), col);
    animPoseMain(*(s32 *)((u8 *)entry + 0x74));
    Mtx34 mtx;
    PSMTXTrans(mtx, 0.0f, -145.0f, 0.0f);
    animPoseDrawMtx(*(s32 *)((u8 *)entry + 0x74), mtx, 1, 0.0f, 1.0f);
    animPoseDrawMtx(*(s32 *)((u8 *)entry + 0x74), mtx, 2, 0.0f, 1.0f);
    animPoseDrawMtx(*(s32 *)((u8 *)entry + 0x74), mtx, 3, 0.0f, 1.0f);
}

s32 func_80ca90b8(EvtEntry * entry, bool isFirstCall)
{
    if (isFirstCall)
    {
        *(s32 *)((u8 *)entry + 0x74) = animPoseEntry("etc_demo", 0);
        animPoseSetFlagF0On(*(s32 *)((u8 *)entry + 0x74), 0x60000000);
        animPoseSetAnim(*(s32 *)((u8 *)entry + 0x74), "S_1", 1);
    }
    dispEntry(11, 4, 420.0f, func_80ca8fc4, entry);
    return 0;
}

}
