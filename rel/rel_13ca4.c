#define camGetPtr _unused_camGetPtr
#define PSVECDistance _unused_PSVECDistance
#define PSVECSubtract _unused_PSVECSubtract
#define PSVECNormalize _unused_PSVECNormalize
#define PSVECScale _unused_PSVECScale
#define angleABf _unused_angleABf
#define GXSetNumChans _unused_GXSetNumChans
#define GXSetChanCtrl _unused_GXSetChanCtrl
#define GXSetChanMatColor _unused_GXSetChanMatColor
#define GXSetNumTevStages _unused_GXSetNumTevStages
#define GXSetTevOrder _unused_GXSetTevOrder
#define GXSetTevOp _unused_GXSetTevOp
#define GXSetTevSwapMode _unused_GXSetTevSwapMode
#define GXSetCullMode _unused_GXSetCullMode
#define GXClearVtxDesc _unused_GXClearVtxDesc
#define GXSetVtxDesc _unused_GXSetVtxDesc
#define GXSetVtxAttrFmt _unused_GXSetVtxAttrFmt
#define GXSetNumTexGens _unused_GXSetNumTexGens
#define GXSetTexCoordGen2 _unused_GXSetTexCoordGen2
#define PSMTXTrans _unused_PSMTXTrans
#define PSMTXRotRad _unused_PSMTXRotRad
#define PSMTXScale _unused_PSMTXScale
#define PSMTXConcat _unused_PSMTXConcat
#define PSMTXIdentity _unused_PSMTXIdentity
#define GXLoadPosMtxImm _unused_GXLoadPosMtxImm
#define GXSetCurrentMtx _unused_GXSetCurrentMtx
#define GXInitTexObj _unused_GXInitTexObj
#define GXLoadTexObj _unused_GXLoadTexObj
#define GXGetTexObjWidth _unused_GXGetTexObjWidth
#define GXGetTexObjHeight _unused_GXGetTexObjHeight
#define GXLoadTexMtxImm _unused_GXLoadTexMtxImm
#define GXBegin _unused_GXBegin
#define memset _unused_memset
#define npcNameToPtr _unused_npcNameToPtr
#define spsndSFXOn_3D _unused_spsndSFXOn_3D
#define sin _unused_sin
#define dispCalcZ _unused_dispCalcZ
#define dispEntry _unused_dispEntry

#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

#undef camGetPtr
#undef PSVECDistance
#undef PSVECSubtract
#undef PSVECNormalize
#undef PSVECScale
#undef angleABf
#undef GXSetNumChans
#undef GXSetChanCtrl
#undef GXSetChanMatColor
#undef GXSetNumTevStages
#undef GXSetTevOrder
#undef GXSetTevOp
#undef GXSetTevSwapMode
#undef GXSetCullMode
#undef GXClearVtxDesc
#undef GXSetVtxDesc
#undef GXSetVtxAttrFmt
#undef GXSetNumTexGens
#undef GXSetTexCoordGen2
#undef PSMTXTrans
#undef PSMTXRotRad
#undef PSMTXScale
#undef PSMTXConcat
#undef PSMTXIdentity
#undef GXLoadPosMtxImm
#undef GXSetCurrentMtx
#undef GXInitTexObj
#undef GXLoadTexObj
#undef GXGetTexObjWidth
#undef GXGetTexObjHeight
#undef GXLoadTexMtxImm
#undef GXBegin
#undef memset
#undef npcNameToPtr
#undef spsndSFXOn_3D
#undef sin
#undef dispCalcZ
#undef dispEntry

extern "C" {

typedef struct TongueWork {
    u8 unk_00[4];
    u8 * npc;
    u8 active;
    u8 pad_09[3];
    Vec3 target;
    f32 progress;
    s32 timer;
    s32 state;
    s32 waitTimer;
} TongueWork;

typedef struct MyGXTexObj {
    u32 dummy[8];
} MyGXTexObj;

extern TongueWork * lbl_80d8c320;
extern u8 lbl_80d8b920[];
extern u8 lbl_80d8c1e0[];

extern u8 * camGetPtr(s32 id);
extern f32 PSVECDistance(Vec3 * a, Vec3 * b);
extern void PSVECSubtract(Vec3 * a, Vec3 * b, Vec3 * ab);
extern void PSVECNormalize(Vec3 * src, Vec3 * dst);
extern void PSVECScale(Vec3 * src, Vec3 * dst, f32 scale);
extern f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern void GXSetNumChans(u8 nChans);
extern void GXSetChanCtrl(s32 chan, u8 enable, s32 amb, s32 mat, u32 light, s32 diff, s32 attn);
extern void GXSetChanMatColor(s32 chan, GXColor * color);
extern void GXSetNumTevStages(u8 nStages);
extern void GXSetTevOrder(s32 stage, s32 coord, s32 map, s32 color);
extern void GXSetTevOp(s32 id, s32 mode);
extern void GXSetTevSwapMode(s32 stage, s32 ras, s32 tex);
extern void GXSetCullMode(s32 mode);
extern void GXClearVtxDesc(void);
extern void GXSetVtxDesc(s32 attr, s32 type);
extern void GXSetVtxAttrFmt(s32 vtxfmt, s32 attr, s32 cnt, s32 type, u8 frac);
extern void GXSetNumTexGens(u8 nTexGens);
extern void GXSetTexCoordGen2(s32 dst, s32 func, s32 src, u32 mtx, u8 norm, u32 post);
extern void PSMTXTrans(Mtx34 m, f32 x, f32 y, f32 z);
extern void PSMTXRotRad(Mtx34 m, char axis, f32 rad);
extern void PSMTXScale(Mtx34 m, f32 x, f32 y, f32 z);
extern void PSMTXConcat(Mtx34 a, Mtx34 b, Mtx34 ab);
extern void PSMTXIdentity(Mtx34 m);
extern void GXLoadPosMtxImm(Mtx34 mtx, u32 id);
extern void GXSetCurrentMtx(u32 id);
extern void GXInitTexObj(MyGXTexObj * obj, void * img, u16 w, u16 h, s32 fmt, s32 wrapS, s32 wrapT, u8 mipmap);
extern void GXLoadTexObj(MyGXTexObj * obj, s32 id);
extern u16 GXGetTexObjWidth(MyGXTexObj * obj);
extern u16 GXGetTexObjHeight(MyGXTexObj * obj);
extern void GXLoadTexMtxImm(Mtx34 mtx, u32 id, s32 type);
extern void GXBegin(u8 type, s32 vtxfmt, u16 nverts);
extern void * memset(void * dst, s32 val, u32 size);
extern u8 * npcNameToPtr(const char * name);
extern void spsndSFXOn_3D(const char * name, Vec3 * pos);
extern f64 sin(f64 x);
extern f32 dispCalcZ(Vec3 * pos);
extern void dispEntry(s32 camId, s32 renderMode, f32 order, void (*cb)(s32, void *), void * param);

void func_80c595a0(s32 camId, void * param);
s32 func_80c59ab4(EvtEntry * entry, bool isFirstCall);
s32 func_80c59d10(EvtEntry * entry, bool isFirstCall);
s32 func_80c59e38(EvtEntry * entry, bool isFirstCall);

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

void func_80c595a0(s32 camId, void * param)
{
    (void)param;
    u8 * cam = camGetPtr(camId);
    TongueWork * wp = lbl_80d8c320;
    u8 * npc = wp->npc;
    if (!wp->active)
    {
        return;
    }

    Vec3 start;
    start.x = *(f32 *)(npc + 0x2a0) - 30.0f;
    start.y = 60.0f + *(f32 *)(npc + 0x2a4);
    start.z = *(f32 *)(npc + 0x2a8);

    Vec3 end;
    end.x = wp->target.x;
    end.y = wp->target.y;
    end.z = wp->target.z;

    f32 w;
    f32 h;
    f32 len = lbl_80d8c320->progress * PSVECDistance(&start, &end);
    f32 ang = 90.0f + angleABf(start.x, start.y, end.x, end.y);

    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    GXColor arg;
    GXColor col = { 0xff, 0xff, 0xff, 0xff };
    *(u32 *)&arg = *(u32 *)&col;
    GXSetChanMatColor(4, &arg);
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
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 30, 0, 125);

    Mtx34 trans;
    Mtx34 scale;
    Mtx34 rot;
    PSMTXTrans(trans, *(f32 *)(npc + 0x2a0) - 30.0f, 60.0f + *(f32 *)(npc + 0x2a4), *(f32 *)(npc + 0x2a8));
    PSMTXRotRad(rot, 'z', 0.017453292f * ang);
    PSMTXScale(scale, 0.6f, 0.5f, 0.5f);
    PSMTXConcat(trans, rot, trans);
    PSMTXConcat(trans, scale, trans);
    PSMTXConcat(*(Mtx34 *)(cam + 0x54), trans, trans);
    GXLoadPosMtxImm(trans, 0);
    GXSetCurrentMtx(0);

    MyGXTexObj texObj;
    GXInitTexObj(&texObj, lbl_80d8b920, 0x70, 0x28, 0xe, 0, 0, 0);
    GXLoadTexObj(&texObj, 0);
    w = (f32)GXGetTexObjWidth(&texObj);
    h = (f32)GXGetTexObjHeight(&texObj);
    PSMTXIdentity(trans);
    GXLoadTexMtxImm(trans, 30, 1);

    GXBegin(0x80, 0, 4);
    gxPos3f32(-len - w, -h / 2.0f, 0.0f);
    gxTex2f32(0.0f, 1.0f);
    gxPos3f32(-len, -h / 2.0f, 0.0f);
    gxTex2f32(1.0f, 1.0f);
    gxPos3f32(-len, h / 2.0f, 0.0f);
    gxTex2f32(1.0f, 0.0f);
    gxPos3f32(-len - w, h / 2.0f, 0.0f);
    gxTex2f32(0.0f, 0.0f);

    GXInitTexObj(&texObj, lbl_80d8c1e0, 0x10, 0x28, 0xe, 0, 0, 0);
    GXLoadTexObj(&texObj, 0);
    w = (f32)GXGetTexObjWidth(&texObj);
    f32 h2 = (f32)GXGetTexObjHeight(&texObj);
    PSMTXScale(scale, len / w, 1.0f, 1.0f);
    GXLoadTexMtxImm(scale, 30, 1);

    GXBegin(0x80, 0, 4);
    gxPos3f32(-len, -h2 / 2.0f, 0.0f);
    gxTex2f32(0.0f, 1.0f);
    gxPos3f32(0.0f, -h2 / 2.0f, 0.0f);
    gxTex2f32(1.0f, 1.0f);
    gxPos3f32(0.0f, h2 / 2.0f, 0.0f);
    gxTex2f32(1.0f, 0.0f);
    gxPos3f32(-len, h2 / 2.0f, 0.0f);
    gxTex2f32(0.0f, 0.0f);
}

s32 func_80c59ab4(EvtEntry * entry, bool isFirstCall)
{
    const char * npcName = (const char *)evtGetValue(entry, entry->pCurData[0]);
    if (isFirstCall)
    {
        memset(lbl_80d8c320, 0, sizeof(TongueWork));
        lbl_80d8c320->npc = npcNameToPtr(npcName);
    }

    if (lbl_80d8c320->active)
    {
        switch (lbl_80d8c320->state)
        {
            case 0:
                spsndSFXOn_3D("SFX_BS_CMK_TONGUE_GO1", &lbl_80d8c320->target);
                lbl_80d8c320->state++;
                // fallthrough
            case 1:
                lbl_80d8c320->progress = (f32)sin((1.5707964f * (f32)lbl_80d8c320->timer) / 15.0f);
                if (++lbl_80d8c320->timer > 15)
                {
                    lbl_80d8c320->state++;
                }
                break;

            case 2:
                lbl_80d8c320->waitTimer--;
                if (lbl_80d8c320->waitTimer == 0)
                {
                    lbl_80d8c320->timer = 0;
                    lbl_80d8c320->state++;
                }
                break;

            case 3:
                spsndSFXOn_3D("SFX_BS_CMK_TONGUE_BACK1", &lbl_80d8c320->target);
                lbl_80d8c320->state++;
                // fallthrough
            case 4:
                lbl_80d8c320->progress = 1.0f - (f32)sin((1.5707964f * (f32)lbl_80d8c320->timer) / 15.0f);
                if (++lbl_80d8c320->timer > 15)
                {
                    lbl_80d8c320->active = 0;
                }
                break;
        }
    }

    dispEntry(5, 7, dispCalcZ((Vec3 *)(lbl_80d8c320->npc + 0x2a0)), func_80c595a0, lbl_80d8c320);
    return 0;
}

s32 func_80c59d10(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    f32 x = evtGetFloat(entry, args[0]);
    f32 y = evtGetFloat(entry, args[1]);
    f32 z = evtGetFloat(entry, args[2]);
    if (isFirstCall)
    {
        lbl_80d8c320->active = 1;
        lbl_80d8c320->target = (Vec3){ x, y, z };
        lbl_80d8c320->progress = 0.0f;
        lbl_80d8c320->timer = 0;
        lbl_80d8c320->state = 0;
        lbl_80d8c320->waitTimer = 10;
    }
    if (1.0f == lbl_80d8c320->progress)
    {
        return 2;
    }
    return 0;
}

s32 func_80c59e38(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtVar * args = entry->pCurData;
    TongueWork * wp = lbl_80d8c320;
    u8 * npc = wp->npc;
    if (wp->active)
    {
        Vec3 start;
        start.x = *(f32 *)(npc + 0x2a0) - 30.0f;
        start.y = 60.0f + *(f32 *)(npc + 0x2a4);
        start.z = *(f32 *)(npc + 0x2a8);

        Vec3 dir;
        dir.x = wp->target.x;
        dir.y = wp->target.y;
        dir.z = wp->target.z;

        f32 len = lbl_80d8c320->progress * PSVECDistance(&start, &dir);
        PSVECSubtract(&dir, &start, &dir);
        PSVECNormalize(&dir, &dir);
        PSVECScale(&dir, &dir, len);

        evtSetFloat(entry, args[0], start.x + dir.x);
        evtSetFloat(entry, args[1], start.y + dir.y);
        evtSetFloat(entry, args[2], 0.0f);
    }
    else
    {
        evtSetFloat(entry, args[0], 0.0f);
        evtSetFloat(entry, args[1], 0.0f);
        evtSetFloat(entry, args[2], 0.0f);
    }
    return 2;
}

}
