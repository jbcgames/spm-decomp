#define GXInitTexObj GXInitTexObj_unused
#define GXInitTexObjLOD GXInitTexObjLOD_unused
#define GXLoadTexObj GXLoadTexObj_unused
#define GXSetTexCopySrc GXSetTexCopySrc_unused
#define GXSetTexCopyDst GXSetTexCopyDst_unused
#define GXCopyTex GXCopyTex_unused
#define GXPixModeSync GXPixModeSync_unused
#define GXGetTexBufferSize GXGetTexBufferSize_unused
#define GXSetBlendMode GXSetBlendMode_unused
#define GXSetZCompLoc GXSetZCompLoc_unused
#define GXSetAlphaCompare GXSetAlphaCompare_unused
#define GXSetZMode GXSetZMode_unused
#define GXSetNumChans GXSetNumChans_unused
#define GXSetChanCtrl GXSetChanCtrl_unused
#define GXSetChanMatColor GXSetChanMatColor_unused
#define GXSetNumTexGens GXSetNumTexGens_unused
#define GXSetNumTevStages GXSetNumTevStages_unused
#define GXLoadTexMtxImm GXLoadTexMtxImm_unused
#define GXSetTexCoordGen2 GXSetTexCoordGen2_unused
#define GXSetTevKColorSel GXSetTevKColorSel_unused
#define GXSetTevKAlphaSel GXSetTevKAlphaSel_unused
#define GXSetTevOrder GXSetTevOrder_unused
#define GXSetTevColorOp GXSetTevColorOp_unused
#define GXSetTevAlphaOp GXSetTevAlphaOp_unused
#define GXSetTevColorIn GXSetTevColorIn_unused
#define GXSetTevAlphaIn GXSetTevAlphaIn_unused
#define GXSetTevSwapMode GXSetTevSwapMode_unused
#define GXSetTevOp GXSetTevOp_unused
#define GXLoadPosMtxImm GXLoadPosMtxImm_unused
#define GXSetCurrentMtx GXSetCurrentMtx_unused
#define GXSetCullMode GXSetCullMode_unused
#define GXClearVtxDesc GXClearVtxDesc_unused
#define GXSetVtxDesc GXSetVtxDesc_unused
#define GXSetVtxAttrFmt GXSetVtxAttrFmt_unused
#define GXBegin GXBegin_unused
#define PSMTXIdentity PSMTXIdentity_unused
#define PSMTXTrans PSMTXTrans_unused
#define npcSetAnim npcSetAnim_unused
#define func_801c9874 func_801c9874_unused
#define extGetPosePtr extGetPosePtr_unused
#define extLoadRenderMode extLoadRenderMode_unused
#define extLoadVertex extLoadVertex_unused
#define extLoadTexture extLoadTexture_unused
#define extLoadTev extLoadTev_unused
#define extDraw extDraw_unused
#define extLoadTextureExit extLoadTextureExit_unused
#define smartAlloc smartAlloc_unused
#include <common.h>
#include <evt_cmd.h>
#include <msl/math.h>
#include <msl/stdio.h>
#include <msl/string.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <wii/os.h>
#undef GXInitTexObj
#undef GXInitTexObjLOD
#undef GXLoadTexObj
#undef GXSetTexCopySrc
#undef GXSetTexCopyDst
#undef GXCopyTex
#undef GXPixModeSync
#undef GXGetTexBufferSize
#undef GXSetBlendMode
#undef GXSetZCompLoc
#undef GXSetAlphaCompare
#undef GXSetZMode
#undef GXSetNumChans
#undef GXSetChanCtrl
#undef GXSetChanMatColor
#undef GXSetNumTexGens
#undef GXSetNumTevStages
#undef GXLoadTexMtxImm
#undef GXSetTexCoordGen2
#undef GXSetTevKColorSel
#undef GXSetTevKAlphaSel
#undef GXSetTevOrder
#undef GXSetTevColorOp
#undef GXSetTevAlphaOp
#undef GXSetTevColorIn
#undef GXSetTevAlphaIn
#undef GXSetTevSwapMode
#undef GXSetTevOp
#undef GXLoadPosMtxImm
#undef GXSetCurrentMtx
#undef GXSetCullMode
#undef GXClearVtxDesc
#undef GXSetVtxDesc
#undef GXSetVtxAttrFmt
#undef GXBegin
#undef PSMTXIdentity
#undef PSMTXTrans
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/evt_npc.h>
#include <spm/memory.h>
#include <spm/npcdrv.h>
#undef npcSetAnim
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>

#undef func_801c9874
#undef extGetPosePtr
#undef extLoadRenderMode
#undef extLoadVertex
#undef extLoadTexture
#undef extLoadTev
#undef extDraw
#undef extLoadTextureExit
#undef smartAlloc
#ifdef __cplusplus
extern "C" {
#endif

typedef struct
{
    const char * modelName;
    const char * animName;
    f32 duration;
} Ls412AnimDef;

typedef struct
{
    char modelName[16];
    char animName[16];
    f32 duration;
    s32 startIdx;
    s32 count;
} Ls412AnimGroup;

typedef struct
{
    s32 active;
    s32 timer;
    f32 x;
    f32 y;
    f32 z;
    u8 unk_14[0x30 - 0x14];
    s32 groupIdx;
    u32 pad_34;
    u64 startTime;
} Ls412CrowdEntry;

typedef struct
{
    s32 count;
    Ls412CrowdEntry * entries;
    Ls412AnimGroup groups[32];
    s32 groupCount;
    Ls412AnimDef * defs;
} Ls412CrowdWork;

typedef struct
{
    u32 flags;
    f32 rotY;
    u32 unk_08;
    Mtx34 * mtx;
    s32 poseIdx;
    u8 unk_14[0x20 - 0x14];
} ExtPoseEntry;

extern Ls412CrowdWork * lbl_80f65868;
extern u8 lbl_80e42720[];
extern u8 lbl_80e42738[];
extern u8 lbl_80e42750[];
extern u8 lbl_80e42788[];
extern u8 lbl_80e427c0[];
extern u8 lbl_80e427f0[];

extern void * func_80094e44(s32, f32, f32, f32);
extern void func_800953e0(void *, s32, s32, s32, s32);
extern void func_80095244(void *, f32, f32, f32);
extern void func_80095258(void *, f32 *, f32 *, f32 *);
extern void func_80095288(void *, u8);
extern void func_80095444(void *, s32);
extern void func_8024fec4(f32, f32, f32);
extern void func_80094020(s32, s32, f32, f32, f32);
extern void * func_8009d498(s32, f32, f32, f32);
extern void npcSetAnim(void *, s32, s32);
extern s32 func_801c9874(void);

extern u32 GXGetTexBufferSize(u16, u16, u32, u8, u8);
extern void GXSetTexCopySrc(u16, u16, u16, u16);
extern void GXSetTexCopyDst(u16, u16, s32, u8);
extern void GXCopyTex(void *, u8);
extern void GXPixModeSync(void);
extern void GXInitTexObj(GXTexObj *, void *, u16, u16, u32, u32, u32, u8);
extern void GXInitTexObjLOD(GXTexObj *, u32, u32, f32, f32, f32, u8, u8, u32);
extern void GXLoadTexObj(GXTexObj *, u32);
extern void GXSetBlendMode(u32, u32, u32, u32);
extern void GXSetZCompLoc(u8);
extern void GXSetAlphaCompare(u32, u8, u32, u32, u8);
extern void GXSetZMode(u8, u32, u8);
extern void GXSetNumChans(u8);
extern void GXSetChanCtrl(u32, u8, u32, u32, u32, u32, u32);
extern void GXSetChanMatColor(u32, GXColor);
extern void GXSetNumTexGens(u8);
extern void GXSetNumTevStages(u8);
extern void GXLoadTexMtxImm(Mtx34, s32, s32);
extern void GXSetTexCoordGen2(s32, s32, s32, s32, u8, s32);
extern void GXSetTevKColorSel(s32, s32);
extern void GXSetTevKAlphaSel(s32, s32);
extern void GXSetTevOrder(u32, u32, u32, u32);
extern void GXSetTevColorOp(s32, s32, s32, s32, u8, s32);
extern void GXSetTevAlphaOp(s32, s32, s32, s32, u8, s32);
extern void GXSetTevColorIn(s32, s32, s32, s32, s32);
extern void GXSetTevAlphaIn(s32, s32, s32, s32, s32);
extern void GXSetTevSwapMode(u32, u32, u32);
extern void GXSetTevOp(u32, u32);
extern void GXLoadPosMtxImm(Mtx34, u32);
extern void GXSetCurrentMtx(u32);
extern void GXSetCullMode(u32);
extern void GXClearVtxDesc(void);
extern void GXSetVtxDesc(u32, u32);
extern void GXSetVtxAttrFmt(u32, u32, u32, u32, u8);
extern void GXBegin(u8, u8, u16);
extern void PSMTXIdentity(Mtx34);
extern void PSMTXTrans(Mtx34, f32, f32, f32);
extern void ** smartAlloc(u32, u8);
extern void sysWaitDrawSync(void);
extern ExtPoseEntry * extGetPosePtr(void);
extern void extLoadRenderMode(void);
extern void extLoadVertex(void);
extern void extLoadTexture(void);
extern void extLoadTev(void);
extern void extDraw(void);
extern void extLoadTextureExit(void);

s32 func_80c7b708(EvtEntry * entry, bool isFirstCall);
s32 func_80c7b790(EvtEntry * entry, bool isFirstCall);
s32 func_80c7b83c(EvtEntry * entry, bool isFirstCall);
s32 func_80c7b8c0(EvtEntry * entry, bool isFirstCall);
void func_80c7ba54(s32 camId, void * param);
s32 func_80c7bedc(EvtEntry * entry, bool isFirstCall);
void func_80c7bf20(s32 camId, void * param);
s32 func_80c7c1b0(EvtEntry * entry, bool isFirstCall);
void func_80c7c1f4(void * npc);
s32 func_80c7c490(EvtEntry * entry, bool isFirstCall);
s32 func_80c7c538(EvtEntry * entry, bool isFirstCall);
s32 func_80c7c580(EvtEntry * entry, bool isFirstCall);
s32 func_80c7c61c(EvtEntry * entry, bool isFirstCall);
s32 func_80c7c6a4(EvtEntry * entry, bool isFirstCall);
s32 func_80c7c8dc(EvtEntry * entry, bool isFirstCall);
s32 func_80c7c92c(EvtEntry * entry, bool isFirstCall);
void func_80c7c98c(void);
s32 func_80c7caec(EvtEntry * entry, bool isFirstCall);
void func_80c7d91c(void);
void func_80c7dbb0(void);
void func_80c7de70(s32 camId, void * param);
void func_80c7dea4(void);
s32 func_80c7dec4(EvtEntry * entry, bool isFirstCall);
s32 func_80c7df48(EvtEntry * entry, bool isFirstCall);
s32 func_80c7e18c(EvtEntry * entry, bool isFirstCall);
s32 func_80c7e214(EvtEntry * entry, bool isFirstCall);
s32 func_80c7e2d0(EvtEntry * entry, bool isFirstCall);

s32 func_80c7b708(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 type = evtGetValue(entry, args[1]);
    void * eff;
    (void)isFirstCall;

    eff = func_80094e44(type, 0.0f, 0.0f, 0.0f);
    func_800953e0(eff, 0, 0, 1, 0);
    effSetName((EffEntry *)eff, name);
    return EVT_RET_CONTINUE;
}

s32 func_80c7b790(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    f32 x = evtGetFloat(entry, args[1]);
    f32 y = evtGetFloat(entry, args[2]);
    f32 z = evtGetFloat(entry, args[3]);
    (void)isFirstCall;

    func_80095244(effNameToPtr(name), x, y, z);
    return EVT_RET_CONTINUE;
}

s32 func_80c7b83c(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    f32 x, y, z;
    (void)isFirstCall;

    func_80095258(effNameToPtr(name), &x, &y, &z);
    evtSetFloat(entry, args[1], x);
    evtSetFloat(entry, args[2], y);
    evtSetFloat(entry, args[3], z);
    return EVT_RET_CONTINUE;
}

s32 func_80c7b8c0(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 idx = evtGetValue(entry, args[1]);
    EffEntry * center = effNameToPtr("konton");
    EffEntry * eff = effNameToPtr(name);
    f32 speed, radius, alpha;
    f32 cx, cy, cz;
    f32 s, c;

    if (isFirstCall)
    {
        *(f32 *)&entry->tempS[0] = 45.0f * (f32)idx;
    }

    speed = evtGetFloat(entry, GW(6));
    radius = evtGetFloat(entry, GW(7));
    alpha = evtGetFloat(entry, GW(8));
    func_80095258(center, &cx, &cy, &cz);
    sincosf(*(f32 *)&entry->tempS[0], &s, &c);
    func_80095244(eff, s * radius + cx, c * radius + cy, 30.0f + cz);
    func_80095288(eff, (u8)alpha);
    *(f32 *)&entry->tempS[0] = reviseAngle(*(f32 *)&entry->tempS[0] - speed);
    return 0;
}

void func_80c7ba54(s32 camId, void * param)
{
    f32 blur = evtGetFloat(NULL, GW(0)) / 100.0f;
    u8 * cam = (u8 *)camGetPtr(camId);
    void ** buf;
    GXTexObj texObj;
    s32 i;
    f32 halfW, halfH;
    volatile f32 * wg = (volatile f32 *)0xCC008000;
    (void)param;

    buf = smartAlloc(GXGetTexBufferSize(608, 480, 4, 0, 0), 3);
    GXSetTexCopySrc(0, 0, 608, 480);
    GXSetTexCopyDst(608, 480, 4, 0);
    GXCopyTex(*buf, 0);
    GXPixModeSync();

    GXInitTexObj(&texObj, *buf, 608, 480, 4, 0, 0, 0);
    GXInitTexObjLOD(&texObj, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    GXLoadTexObj(&texObj, 0);

    GXSetBlendMode(1, 4, 5, 0);
    GXSetZCompLoc(1);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetZMode(0, 3, 0);
    GXSetNumChans(0);
    GXSetChanCtrl(4, 0, 0, 0, 0, 2, 2);
    GXSetNumTexGens(8);
    GXSetNumTevStages(8);

    for (i = 0; i < 8; i++)
    {
        Mtx34 mtx;
        f32 ang = (f32)i * 6.2831855f;
        f32 cy = (f32)cos(ang * 0.125f);
        mtx[0][3] = 304.0f;
        f32 sx = (f32)sin(6.2831855f * (f32)i * 0.125f);
        PSMTXTrans(mtx, blur * sx / 100.0f, blur * cy / 100.0f, 0.0f);
        GXLoadTexMtxImm(mtx, (30 + i * 3), 1);
        GXSetTexCoordGen2(i, 1, 4, (30 + i * 3), 0, 125);
        GXSetTevKColorSel(i, 7);
        GXSetTevKAlphaSel(i, 7);
        GXSetTevOrder((u32)i, (u32)i, 0, 255);
        GXSetTevColorOp(i, 0, 0, 0, 1, 0);
        GXSetTevAlphaOp(i, 0, 0, 0, 1, 0);
        GXSetTevColorIn(i, 15, 8, 14, i == 0 ? 15 : 0);
        GXSetTevAlphaIn(i, 7, 4, 6, i == 0 ? 7 : 0);
        GXSetTevSwapMode((u32)i, 0, 0);
    }

    GXLoadPosMtxImm(*(Mtx34 *)(cam + 0x54), 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(2);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(13, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 13, 1, 4, 0);

    GXBegin(0x80, 0, 4);
    halfH = 240.0f;
    halfW = halfH * *(f32 *)(cam + 0x18c);
    *wg = -halfW; *wg = halfH;  *wg = 0.0f; *wg = 0.0f; *wg = 0.0f;
    *wg = halfW;  *wg = halfH;  *wg = 0.0f; *wg = 1.0f; *wg = 0.0f;
    *wg = halfW;  *wg = -halfH; *wg = 0.0f; *wg = 1.0f; *wg = 1.0f;
    *wg = -halfW; *wg = -halfH; *wg = 0.0f; *wg = 0.0f; *wg = 1.0f;
    sysWaitDrawSync();
}

s32 func_80c7bedc(EvtEntry * entry, bool isFirstCall)
{
    (void)entry;
    (void)isFirstCall;
    dispEntry(11, 4, 1200.0f, func_80c7ba54, NULL);
    return 0;
}

void func_80c7bf20(s32 camId, void * param)
{
    f32 h = evtGetFloat(NULL, GW(1));
    u8 * cam = (u8 *)camGetPtr(camId);
    f32 halfW;
    s16 topY, botY;
    volatile f32 * wg = (volatile f32 *)0xCC008000;
    (void)param;

    GXSetZMode(0, 3, 0);
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 0, 0, 2, 2);
    {
        GXColor col = { 0, 0, 0, 0xFF };
        GXSetChanMatColor(4, col);
    }
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 255, 255, 4);
    GXSetTevOp(0, 4);
    GXSetTevSwapMode(0, 0, 0);
    GXLoadPosMtxImm(*(Mtx34 *)(cam + 0x54), 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(2);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);

    GXBegin(0x80, 0, 8);
    halfW = 240.0f * *(f32 *)(cam + 0x18c);
    topY = (s16)(240.0f - h);
    botY = (s16)(-240.0f + h);

    *wg = -halfW; *wg = 240.0f;    *wg = 0.0f;
    *wg = halfW;  *wg = 240.0f;    *wg = 0.0f;
    *wg = halfW;  *wg = (f32)topY; *wg = 0.0f;
    *wg = -halfW; *wg = (f32)topY; *wg = 0.0f;

    *wg = -halfW; *wg = (f32)botY; *wg = 0.0f;
    *wg = halfW;  *wg = (f32)botY; *wg = 0.0f;
    *wg = halfW;  *wg = -240.0f;   *wg = 0.0f;
    *wg = -halfW; *wg = -240.0f;   *wg = 0.0f;
}

s32 func_80c7c1b0(EvtEntry * entry, bool isFirstCall)
{
    (void)entry;
    (void)isFirstCall;
    dispEntry(11, 4, 1100.0f, func_80c7bf20, NULL);
    return 0;
}

void func_80c7c1f4(void * npcPtr)
{
    u8 * npc = (u8 *)npcPtr;
    s32 dir = *(s32 *)(npc + 0x508);
    u8 * cam = (u8 *)camGetPtr(CAM_ID_3D);
    u32 flags = *(u32 *)(npc + 0x88);
    f32 angle;
    s32 isBack = 0;

    if ((flags & 0x01000000) == 0)
    {
        if ((flags & 0x20) != 0)
        {
            angle = *(f32 *)(npc + 0x104);
        }
        else if (dir > 0)
        {
            angle = 180.0f;
        }
        else
        {
            angle = 0.0f;
        }
    }
    else
    {
        angle = 0.0f;
    }

    angle = angle + *(f32 *)(npc + 0x4e8) + *(f32 *)(npc + 0x3c4) - *(f32 *)(npc + 0x3c8)
          + *(f32 *)(npc + 0x3e8) + *(f32 *)(npc + 0xb8);

    if ((flags & 0x100) != 0)
    {
        if (camCheck3d(CAM_ID_3D) != 0)
        {
            angle += -angleABf(*(f32 *)(cam + 0x15c), *(f32 *)(cam + 0x164),
                               *(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a8));
        }
        else
        {
            angle += -*(f32 *)((u8 *)camGetPtr(CAM_ID_3D) + 0x180);
        }
    }

    angle += angleABf(*(f32 *)(cam + 0x15c), *(f32 *)(cam + 0x164),
                      *(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a8));
    if (fabsf(compAngle(0.0f, reviseAngle(angle))) > 90.0f && (*(u32 *)(npc + 0x88) & 0x40) == 0)
    {
        isBack = 1;
    }

    if (isBack != 0)
    {
        u8 * cur = *(u8 **)(npc + 0x8c);
        if (cur == lbl_80e42720)
        {
            *(u8 **)(npc + 0x8c) = lbl_80e42738;
            npcSetAnim(npc, *(s32 *)(npc + 0x10c), 1);
        }
        else if (cur == lbl_80e42750)
        {
            *(u8 **)(npc + 0x8c) = lbl_80e42788;
            npcSetAnim(npc, *(s32 *)(npc + 0x10c), 1);
        }
        else if (cur == lbl_80e427c0)
        {
            *(u8 **)(npc + 0x8c) = lbl_80e427f0;
            npcSetAnim(npc, *(s32 *)(npc + 0x10c), 1);
        }
    }
    else
    {
        u8 * cur = *(u8 **)(npc + 0x8c);
        if (cur == lbl_80e42738)
        {
            *(u8 **)(npc + 0x8c) = lbl_80e42720;
            npcSetAnim(npc, *(s32 *)(npc + 0x10c), 1);
        }
        else if (cur == lbl_80e42788)
        {
            *(u8 **)(npc + 0x8c) = lbl_80e42750;
            npcSetAnim(npc, *(s32 *)(npc + 0x10c), 1);
        }
        else if (cur == lbl_80e427f0)
        {
            *(u8 **)(npc + 0x8c) = lbl_80e427c0;
            npcSetAnim(npc, *(s32 *)(npc + 0x10c), 1);
        }
    }
}

s32 func_80c7c490(EvtEntry * entry, bool isFirstCall)
{
    u8 * npc = (u8 *)npcNameToPtr_NoAssert("book");
    (void)entry;
    (void)isFirstCall;

    if (npc != NULL)
    {
        f32 s = (f32)sin((f32)(*(u32 *)((u8 *)gp + 0x14)) / 20.0f);
        *(f32 *)(npc + 0x2a4) += (s * 0.5f) / 3.0f;
    }
    return 0;
}

s32 func_80c7c538(EvtEntry * entry, bool isFirstCall)
{
    (void)entry;
    (void)isFirstCall;
    effSetName((EffEntry *)func_80094e44(16, 0.0f, 0.0f, 0.0f), "eff");
    return EVT_RET_CONTINUE;
}

s32 func_80c7c580(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    f32 x = evtGetFloat(entry, args[0]);
    f32 y = evtGetFloat(entry, args[1]);
    f32 z = evtGetFloat(entry, args[2]);
    (void)isFirstCall;

    func_80095244(effNameToPtr("eff"), x, y, z);
    return EVT_RET_CONTINUE;
}

s32 func_80c7c61c(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    f32 x, y, z;
    (void)isFirstCall;

    func_80095258(effNameToPtr("eff"), &x, &y, &z);
    evtSetFloat(entry, args[0], x);
    evtSetFloat(entry, args[1], y);
    evtSetFloat(entry, args[2], z);
    return EVT_RET_CONTINUE;
}

s32 func_80c7c6a4(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    f32 tx = evtGetFloat(entry, args[0]);
    f32 ty = evtGetFloat(entry, args[1]);
    f32 tz = evtGetFloat(entry, args[2]);
    f32 height = evtGetFloat(entry, args[3]);
    s32 durMs = evtGetValue(entry, args[4]);
    EffEntry * eff = effNameToPtr("eff");
    s32 elapsed;

    if (isFirstCall)
    {
        f32 sx, sy, sz;
        f32 a, b;
        func_80095258(eff, &sx, &sy, &sz);
        *(f32 *)((u8 *)entry + 0x80) = sx;
        *(f32 *)((u8 *)entry + 0x84) = sy;
        *(f32 *)((u8 *)entry + 0x88) = sz;
        *(u64 *)((u8 *)entry + 0x190) = *(u64 *)((u8 *)entry + 0x0);
        a = -4.0f * height;
        b = (ty - sy) - a;
        *(f32 *)((u8 *)entry + 0x78) = a;
        *(f32 *)((u8 *)entry + 0x7c) = b;
    }

    elapsed = (s32)((*(u32 *)((u8 *)entry + 0x4) - *(u32 *)((u8 *)entry + 0x194))
                    / ((*(u32 *)0x800000F8 >> 2) / 1000));
    if (elapsed < durMs)
    {
        f32 t = (f32)elapsed / (f32)durMs;
        f32 x = intplGetValue(0, *(f32 *)((u8 *)entry + 0x80), tx, elapsed, durMs);
        f32 z = intplGetValue(0, *(f32 *)((u8 *)entry + 0x88), tz, elapsed, durMs);
        f32 y = (*(f32 *)((u8 *)entry + 0x78) * t + *(f32 *)((u8 *)entry + 0x7c)) * t
              + *(f32 *)((u8 *)entry + 0x84);
        func_80095244(eff, x, y, z);
        return 0;
    }
    func_80095244(eff, tx, ty, tz);
    return EVT_RET_CONTINUE;
}

s32 func_80c7c8dc(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    s32 val = evtGetValue(entry, args[0]);
    (void)isFirstCall;

    func_80095444(effNameToPtr("eff"), val);
    return EVT_RET_CONTINUE;
}

s32 func_80c7c92c(EvtEntry * entry, bool isFirstCall)
{
    f32 x, y, z;
    (void)entry;
    (void)isFirstCall;

    func_80095258(effNameToPtr("eff"), &x, &y, &z);
    func_8024fec4(x, y, 50.0f + z);
    return EVT_RET_CONTINUE;
}

void func_80c7c98c(void)
{
    Ls412AnimDef * def = lbl_80f65868->defs;
    char curModel[32];
    char curAnim[32];
    s32 idx = 0;
    s32 startIdx;

    strcpy(curModel, "");
    strcpy(curAnim, "");
    lbl_80f65868->groupCount = -1;

    do
    {
        if (strcmp(def->modelName, curModel) != 0 || strcmp(def->animName, curAnim) != 0)
        {
            strcpy(curModel, def->modelName);
            strcpy(curAnim, def->animName);
            startIdx = idx;
            lbl_80f65868->groupCount++;
        }
        strcpy(lbl_80f65868->groups[lbl_80f65868->groupCount].modelName, curModel);
        strcpy(lbl_80f65868->groups[lbl_80f65868->groupCount].animName, curAnim);
        lbl_80f65868->groups[lbl_80f65868->groupCount].startIdx = startIdx;
        lbl_80f65868->groups[lbl_80f65868->groupCount].count = (idx - startIdx) + 1;
        lbl_80f65868->groups[lbl_80f65868->groupCount].duration = def->duration;
        idx++;
        def++;
    } while (def->modelName != NULL);

    lbl_80f65868->groupCount++;
}

s32 func_80c7caec(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    s32 num = 0;
    s32 i;
    (void)isFirstCall;

    lbl_80f65868 = (Ls412CrowdWork *)__memAlloc(HEAP_MAP, sizeof(Ls412CrowdWork));
    memset(lbl_80f65868, 0, sizeof(Ls412CrowdWork));
    lbl_80f65868->count = 800;
    lbl_80f65868->entries = (Ls412CrowdEntry *)__memAlloc(HEAP_MAP, (u32)(lbl_80f65868->count * 64));
    memset(lbl_80f65868->entries, 0, (u32)(lbl_80f65868->count * 64));
    lbl_80f65868->defs = (Ls412AnimDef *)__memAlloc(HEAP_MAP, 0x600);
    memset(lbl_80f65868->defs, 0, 0x600);

    for (i = 0; i < 15; i++)
    {
        lbl_80f65868->defs[num].modelName = "e_kuribo";
        lbl_80f65868->defs[num].animName = "kuribo_S_1";
        lbl_80f65868->defs[num].duration = 2.0f * (f32)i;
        num++;
    }
    for (i = 0; i < 15; i++)
    {
        lbl_80f65868->defs[num].modelName = "e_kuribo";
        lbl_80f65868->defs[num].animName = "toge_kuribo_S_1";
        lbl_80f65868->defs[num].duration = 2.0f * (f32)i;
        num++;
    }
    for (i = 0; i < 15; i++)
    {
        lbl_80f65868->defs[num].modelName = "e_kuribo";
        lbl_80f65868->defs[num].animName = "pata_kuribo_S_1";
        lbl_80f65868->defs[num].duration = 2.0f * (f32)i;
        num++;
    }
    for (i = 0; i < 8; i++)
    {
        lbl_80f65868->defs[num].modelName = "n_noko_2";
        lbl_80f65868->defs[num].animName = "NKT_T_1";
        lbl_80f65868->defs[num].duration = 2.0f * (f32)i;
        num++;
    }
    for (i = 0; i < 7; i++)
    {
        lbl_80f65868->defs[num].modelName = "n_noko_2";
        lbl_80f65868->defs[num].animName = "PTP_T_1";
        lbl_80f65868->defs[num].duration = 2.0f * (f32)i;
        num++;
    }
    for (i = 0; i < 10; i++)
    {
        lbl_80f65868->defs[num].modelName = "e_burosu_h";
        lbl_80f65868->defs[num].animName = "BRO_T_1";
        lbl_80f65868->defs[num].duration = 3.0f * (f32)i;
        num++;
    }
    for (i = 0; i < 6; i++)
    {
        lbl_80f65868->defs[num].modelName = "e_kamek";
        lbl_80f65868->defs[num].animName = "KMK_T_1";
        lbl_80f65868->defs[num].duration = 2.0f * (f32)i;
        num++;
    }

    lbl_80f65868->defs[num].modelName = NULL;
    if (num >= 128)
    {
        __assert2("ls4_12.c", 0x791, "num < max", "\x82\xa8\x82\xa8\x82\xb7\x82\xac\n");
    }

    evtSetValue(entry, args[0], (s32)lbl_80f65868->defs);
    return EVT_RET_CONTINUE;
}

void func_80c7d91c(void)
{
    ExtPoseEntry * pose = extGetPosePtr();
    Ls412CrowdEntry * ent = lbl_80f65868->entries;
    s32 i;
    char name[64];

    func_80c7c98c();

    for (i = 0; i < lbl_80f65868->count; i++, pose++, ent++)
    {
        ent->x = -600.0f + frand(600.0f);
        ent->y = 0.0f;
        ent->z = -180.0f + 30.0f * (f32)(rand() % 10);
        pose->flags |= 7;
        PSMTXIdentity(*pose->mtx);
        (*pose->mtx)[0][3] = ent->x;
        (*pose->mtx)[1][3] = ent->y;
        (*pose->mtx)[2][3] = ent->z;
        pose->rotY = 270.0f;
        pose->poseIdx = 0;
        ent->groupIdx = rand() % lbl_80f65868->groupCount;
        ent->startTime = *(u64 *)((u8 *)gp + 0xf8) + (u64)(s64)rand();
        if (ent->groupIdx == 2 || ent->groupIdx == 4)
        {
            ent->y = frand(300.0f);
        }
    }

    for (i = 0; i < 12; i++)
    {
        u8 * npc;
        sprintf(name, "e%02d", i + 1);
        npc = (u8 *)npcNameToPtr(name);
        *(f32 *)(npc + 0x2a0) = (-400.0f + (f32)(i * 33)) + frand(10.0f);
        *(f32 *)(npc + 0x2a4) = 0.0f;
        *(f32 *)(npc + 0x2a8) = 150.0f;
        *(s32 *)(npc + 0x508) = 1;
    }
}

void func_80c7dbb0(void)
{
    ExtPoseEntry * pose = extGetPosePtr();
    Ls412CrowdEntry * ent = lbl_80f65868->entries;
    s32 i;

    for (i = 0; i < lbl_80f65868->count; i++, pose++, ent++)
    {
        if (ent->active != 0)
        {
            if (ent->timer == 0)
            {
                pose->rotY = (f32)(irand(1000) > 500 ? 90 : 270);
                ent->timer = irand(120) + 30;
            }
            ent->timer--;
        }
        (*pose->mtx)[0][3] = ent->x;
        (*pose->mtx)[1][3] = ent->y;
        (*pose->mtx)[2][3] = ent->z;
    }

    pose = extGetPosePtr();
    for (i = 0; i < lbl_80f65868->count; i++, pose++)
    {
        Ls412CrowdEntry * e = &lbl_80f65868->entries[i];
        Ls412AnimGroup * g = &lbl_80f65868->groups[e->groupIdx];
        u64 now = *(u64 *)((u8 *)gp + 0xf8);
        u64 ms = (now - e->startTime) / ((*(u32 *)0x800000F8 >> 2) / 1000);
        f32 t = (60.0f * (f32)ms) / 1000.0f / g->duration;
        if (t >= 1.0f)
        {
            e->startTime = now;
            t = 0.0f;
        }
        pose->poseIdx = g->startIdx + (s32)((f32)(g->count - 1) * t);
    }

    if (lbl_80f65868->entries[0].active != 0)
    {
        char name[64];
        for (i = 0; i < 12; i++)
        {
            u8 * npc;
            sprintf(name, "e%02d", i + 1);
            npc = (u8 *)npcNameToPtr(name);
            if (func_801c9874() != 0 && irand(1000) < 10)
            {
                *(s32 *)(npc + 0x508) = -*(s32 *)(npc + 0x508);
            }
        }
    }
}

void func_80c7de70(s32 camId, void * param)
{
    (void)camId;
    (void)param;
    extLoadRenderMode();
    extLoadVertex();
    extLoadTexture();
    extLoadTev();
    extDraw();
    extLoadTextureExit();
}

void func_80c7dea4(void)
{
    dispEntry(5, 7, 0.0f, func_80c7de70, NULL);
}

s32 func_80c7dec4(EvtEntry * entry, bool isFirstCall)
{
    Ls412CrowdEntry * ent;
    s32 i;
    (void)entry;
    (void)isFirstCall;

    extGetPosePtr();
    ent = lbl_80f65868->entries;
    for (i = 0; i < lbl_80f65868->count; i++, ent++)
    {
        ent->active = 1;
        ent->timer = irand(60);
    }
    return EVT_RET_CONTINUE;
}

s32 func_80c7df48(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = (u8 *)evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));
    f32 tx = evtGetFloat(entry, args[1]);
    f32 ty = evtGetFloat(entry, args[2]);
    f32 tz = evtGetFloat(entry, args[3]);
    f32 height = evtGetFloat(entry, args[4]);
    s32 durMs = evtGetValue(entry, args[5]);
    s32 elapsed;

    if (isFirstCall)
    {
        *(f32 *)(npc + 0x47c) = *(f32 *)(npc + 0x2a0);
        *(f32 *)(npc + 0x480) = *(f32 *)(npc + 0x2a4);
        *(f32 *)(npc + 0x484) = *(f32 *)(npc + 0x2a8);
        *(u64 *)((u8 *)entry + 0x190) = *(u64 *)((u8 *)entry + 0x0);
        *(f32 *)((u8 *)entry + 0x78) = -4.0f * height;
        *(f32 *)((u8 *)entry + 0x7c) = (ty - *(f32 *)(npc + 0x480)) - *(f32 *)((u8 *)entry + 0x78);
        spsndSFXOn_3D("SFX_P_LUIGI_JUMP1", (Vec3 *)(npc + 0x2a0));
    }

    elapsed = (s32)((*(u32 *)((u8 *)entry + 0x4) - *(u32 *)((u8 *)entry + 0x194))
                    / ((*(u32 *)0x800000F8 >> 2) / 1000));
    if (elapsed < durMs)
    {
        f32 t = (f32)elapsed / (f32)durMs;
        *(f32 *)(npc + 0x2a0) = intplGetValue(0, *(f32 *)(npc + 0x47c), tx, elapsed, durMs);
        *(f32 *)(npc + 0x2a8) = intplGetValue(0, *(f32 *)(npc + 0x484), tz, elapsed, durMs);
        *(f32 *)(npc + 0x2a4) = (*(f32 *)((u8 *)entry + 0x78) * t + *(f32 *)((u8 *)entry + 0x7c)) * t
                              + *(f32 *)(npc + 0x480);
        return 0;
    }

    {
        Vec3 endPos = { tx, ty, tz };
        *(f32 *)(npc + 0x2a0) = endPos.x;
        *(f32 *)(npc + 0x2a4) = endPos.y;
        *(f32 *)(npc + 0x2a8) = endPos.z;
    }
    return EVT_RET_CONTINUE;
}

s32 func_80c7e18c(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    f32 x = evtGetFloat(entry, args[0]);
    f32 y = evtGetFloat(entry, args[1]);
    f32 z = evtGetFloat(entry, args[2]);
    (void)isFirstCall;

    func_80094020(0, 0, x, y, z);
    return EVT_RET_CONTINUE;
}

s32 func_80c7e214(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 type = evtGetValue(entry, args[1]);
    f32 x = evtGetFloat(entry, args[2]);
    f32 y = evtGetFloat(entry, args[3]);
    f32 z = evtGetFloat(entry, args[4]);
    void * eff;
    (void)isFirstCall;

    eff = func_8009d498(type, x, y, z);
    effSetName((EffEntry *)eff, name);
    return EVT_RET_CONTINUE;
}

s32 func_80c7e2d0(EvtEntry * entry, bool isFirstCall)
{
    u8 * eff = (u8 *)effNameToPtr("fukidashi");
    (void)entry;
    (void)isFirstCall;

    *(s32 *)(*(u8 **)(eff + 0xc) + 0x4c) = 9;
    return EVT_RET_CONTINUE;
}

#ifdef __cplusplus
}
#endif
