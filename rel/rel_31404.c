#define mtxGetRotationElement _unused_mtxGetRotationElement
#define PSMTXConcat _unused_PSMTXConcat
#define PSMTXMultVec _unused_PSMTXMultVec
#define GXSetZCompLoc _unused_GXSetZCompLoc
#define GXSetAlphaCompare _unused_GXSetAlphaCompare
#define GXSetBlendMode _unused_GXSetBlendMode
#define GXSetZMode _unused_GXSetZMode
#define GXSetNumChans _unused_GXSetNumChans
#define GXSetNumTexGens _unused_GXSetNumTexGens
#define GXSetTexCoordGen2 _unused_GXSetTexCoordGen2
#define GXSetNumTevStages _unused_GXSetNumTevStages
#define GXSetTevOp _unused_GXSetTevOp
#define GXSetTevOrder _unused_GXSetTevOrder
#define GXSetTevColorIn _unused_GXSetTevColorIn
#define GXSetCullMode _unused_GXSetCullMode
#define GXClearVtxDesc _unused_GXClearVtxDesc
#define GXSetVtxDesc _unused_GXSetVtxDesc
#define GXSetVtxAttrFmt _unused_GXSetVtxAttrFmt
#define GXLoadPosMtxImm _unused_GXLoadPosMtxImm
#define GXSetCurrentMtx _unused_GXSetCurrentMtx
#define GXProject _unused_GXProject
#define GXLoadTexMtxImm _unused_GXLoadTexMtxImm
#define GXLoadTexObj _unused_GXLoadTexObj
#define GXBegin _unused_GXBegin
#define TPLGetGXTexObjFromPalette _unused_TPLGetGXTexObjFromPalette

#include <common.h>
#include <spm/dispdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/filemgr.h>
#include <spm/memory.h>
#include <spm/system.h>
#include <msl/string.h>

#undef PSMTXConcat
#undef PSMTXMultVec
#undef GXSetZCompLoc
#undef GXSetAlphaCompare
#undef GXSetBlendMode
#undef GXSetZMode
#undef GXSetNumChans
#undef GXSetNumTexGens
#undef GXSetTexCoordGen2
#undef GXSetNumTevStages
#undef GXSetTevOp
#undef GXSetTevOrder
#undef GXSetTevColorIn
#undef GXSetCullMode
#undef GXClearVtxDesc
#undef GXSetVtxDesc
#undef GXSetVtxAttrFmt
#undef GXLoadPosMtxImm
#undef GXSetCurrentMtx
#undef GXProject
#undef GXLoadTexMtxImm
#undef GXLoadTexObj
#undef GXBegin
#undef TPLGetGXTexObjFromPalette
#undef mtxGetRotationElement

extern "C" {

typedef struct {
    FileEntry * file;
    f32 curScale;
    f32 targetScale;
    s32 flag;
} Rel31404Work;

extern Rel31404Work * lbl_80e0f610;
extern u8 * gp;
extern u8 lbl_80439b70[];

extern void * camGetPtr(s32 id);
extern void * marioGetPtr(void);
extern void * mapGetWork(void);
extern const char * getSpmarioDVDRoot(void);
extern s32 func_802498b0(void);
extern f32 func_801318bc(void);
extern void mtxGetRotationElement(Mtx34 src, Mtx34 dst, s32 a, s32 b);
extern void PSMTXConcat(const Mtx34 a, const Mtx34 b, Mtx34 ab);
extern void PSMTXMultVec(const Mtx34 m, const Vec3 * src, Vec3 * dst);
extern s32 func_80061cd0(Vec3 pos, f32 radius);
extern void func_800679d0(void * cb);
extern void func_801d0640(void * list, s32 maxCount, s32 mode, Vec3 minPos, Vec3 maxPos, s32 unk1, s32 unk2);
extern void func_801c7f68(s32 unk0, void * npc, s32 unk2, s32 unk3, s32 unk4, s32 unk5);
extern void func_801aaca4(void * npc);

extern void GXSetZCompLoc(u8 beforeTex);
extern void GXSetAlphaCompare(s32 comp0, u8 ref0, s32 op, s32 comp1, u8 ref1);
extern void GXSetBlendMode(s32 type, s32 srcFactor, s32 dstFactor, s32 op);
extern void GXSetZMode(u8 compareEnable, s32 func, u8 updateEnable);
extern void GXSetNumChans(u8 nChans);
extern void GXSetNumTexGens(u8 nTexGens);
extern void GXSetTexCoordGen2(s32 dstCoord, s32 func, s32 srcParam, u32 mtx, u8 normalize, u32 postMtx);
extern void GXSetNumTevStages(u8 nStages);
extern void GXSetTevOp(s32 id, s32 mode);
extern void GXSetTevOrder(s32 stage, s32 coord, s32 map, s32 color);
extern void GXSetTevColorIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
extern void GXSetCullMode(s32 mode);
extern void GXClearVtxDesc(void);
extern void GXSetVtxDesc(s32 attr, s32 type);
extern void GXSetVtxAttrFmt(s32 vtxfmt, s32 attr, s32 cnt, s32 type, u8 frac);
extern void GXLoadPosMtxImm(const Mtx34 mtx, u32 id);
extern void GXSetCurrentMtx(u32 id);
extern void GXProject(f32 x, f32 y, f32 z, const Mtx34 mtx, const f32 * pm, const f32 * vp, f32 * sx, f32 * sy, f32 * sz);
extern void GXLoadTexMtxImm(const Mtx34 mtx, u32 id, s32 type);
extern void GXLoadTexObj(void * obj, s32 id);
extern void GXBegin(u8 type, u8 vtxfmt, u16 nverts);
extern void TPLGetGXTexObjFromPalette(void * pal, void * to, u32 id);

FileEntry * func_80c76d00(void);
void func_80c76d10(s32 camId, void * param);
void func_80c77260(void);
s32 func_80c772a8(EvtEntry * entry, bool isFirstCall);
s32 func_80c77380(EvtEntry * entry, bool isFirstCall);
s32 func_80c774c4(EvtEntry * entry, bool isFirstCall);
s32 func_80c774fc(void);
s32 func_80c775b0(EvtEntry * entry, bool isFirstCall);

FileEntry * func_80c76d00(void)
{
    return lbl_80e0f610->file;
}

void func_80c76d10(s32 camId, void * param)
{
    (void)param;
    Mtx34 m1, m2;
    u8 * cam = (u8 *)camGetPtr(camId);
    if (__fabsf(lbl_80e0f610->curScale - lbl_80e0f610->targetScale) < 0.01f && lbl_80e0f610->targetScale < 0.2f)
    {
        return;
    }
    if (func_802498b0() != 0)
    {
        return;
    }

    GXSetZCompLoc(1);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetBlendMode(1, 4, 5, 7);
    GXSetZMode(0, 7, 0);
    GXSetNumChans(0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x1e, 0, 0x7d);
    GXSetNumTevStages(1);
    GXSetTevOp(0, 3);
    GXSetTevOrder(0, 0, 0, 0xff);
    GXSetTevColorIn(0, 0xf, 0xf, 0xf, 0xf);
    GXSetCullMode(2);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xd, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xd, 1, 4, 0);
    GXLoadPosMtxImm(*(Mtx34 *)(cam + 0x54), 0);
    GXSetCurrentMtx(0);

    u8 * mario = (u8 *)marioGetPtr();
    u8 * cam5 = (u8 *)camGetPtr(5);
    Vec3 pos = *(Vec3 *)(mario + 0x5c);
    if (*(u32 *)(mario + 8) & 0x40)
    {
        Vec3 off = { 0.0f, 0.0f, 0.0f };
        off.y = func_801318bc() / 2.0f;
        Mtx34 rot;
        mtxGetRotationElement(*(Mtx34 *)(mario + 0x130c), rot, 'y', 'z');
        PSMTXMultVec(rot, &off, &off);
        pos.y += off.y;
    }
    else
    {
        pos.y += func_801318bc() / 2.0f;
    }

    f32 sx, sy, sz;
    GXProject(pos.x, pos.y, pos.z, *(Mtx34 *)(cam5 + 0x54), (f32 *)(cam5 + 0x38), (f32 *)(cam5 + 0x20), &sx, &sy, &sz);
    sx -= 304.0f;
    sy = 240.0f - sy;
    if (lbl_80e0f610->flag != 0)
    {
        if (sx < -304.0f)
        {
            sx = -304.0f;
        }
        if (sx > 304.0f)
        {
            sx = 304.0f;
        }
        if (sy < -240.0f)
        {
            sy = -240.0f;
        }
        if (sy > 240.0f)
        {
            sy = 240.0f;
        }
    }

    sx *= ((f32)*(u16 *)(gp + 0x1a) * *(f32 *)(cam5 + 0x18c)) / (f32)*(u16 *)(gp + 0x18);
    sx /= (f32)*(u16 *)(gp + 0x1a) * *(f32 *)(cam5 + 0x18c);
    sy /= (f32)*(u16 *)(gp + 0x1a);

    u8 * cam11 = (u8 *)camGetPtr(11);
    PSMTXTrans(m1, 0.5f, 0.5f, 0.0f);
    PSMTXScale(m2, lbl_80e0f610->curScale * *(f32 *)(cam11 + 0x18c), lbl_80e0f610->curScale, 1.0f);
    PSMTXConcat(m1, m2, m2);
    PSMTXTrans(m1, -0.5f - sx, -0.5f + sy, 0.0f);
    PSMTXConcat(m2, m1, m1);
    GXLoadTexMtxImm(m1, 0x1e, 1);

    u8 texObj[0x20];
    TPLGetGXTexObjFromPalette(**(void ***)((u8 *)lbl_80e0f610->file + 0xa4), texObj, (*(u32 *)(gp + 0x14) / 10) & 3);
    GXLoadTexObj(texObj, 0);

    GXBegin(0x80, 0, 4);
    f32 hw = ((f32)*(u16 *)(gp + 0x1a) * *(f32 *)(cam + 0x18c)) / 2.0f;
    f32 hh = (f32)*(u16 *)(gp + 0x1a) / 2.0f;
    volatile f32 * wg = (volatile f32 *)0xCC008000;
    *wg = -hw; *wg = hh;  *wg = 0.0f; *wg = 0.0f; *wg = 0.0f;
    *wg = hw;  *wg = hh;  *wg = 0.0f; *wg = 1.0f; *wg = 0.0f;
    *wg = hw;  *wg = -hh; *wg = 0.0f; *wg = 1.0f; *wg = 1.0f;
    *wg = -hw; *wg = -hh; *wg = 0.0f; *wg = 0.0f; *wg = 1.0f;
}

void func_80c77260(void)
{
    if (lbl_80e0f610->file != NULL)
    {
        fileFree(lbl_80e0f610->file);
    }
    memset(lbl_80e0f610, 0, sizeof(Rel31404Work));
}

s32 func_80c772a8(EvtEntry * entry, bool isFirstCall)
{
    (void)entry;
    if (isFirstCall)
    {
        memset(lbl_80e0f610, 0, sizeof(Rel31404Work));
    }
    if (!fileAsyncf(4, NULL, "%s/eff/stg7.tpl", getSpmarioDVDRoot()))
    {
        return 0;
    }
    lbl_80e0f610->file = fileAllocf(4, "%s/eff/stg7.tpl", getSpmarioDVDRoot());
    if (strncmp((const char *)(gp + 0x44), "an2", 3) == 0)
    {
        func_800679d0((void *)func_80c774fc);
    }
    *(void **)((u8 *)mapGetWork() + 0x1a0) = (void *)func_80c77260;
    return EVT_RET_CONTINUE;
}

s32 func_80c77380(EvtEntry * entry, bool isFirstCall)
{
    (void)entry;
    u8 * mario = (u8 *)marioGetPtr();
    s32 lit = func_80061cd0(*(Vec3 *)(mario + 0x5c), 10000.0f);
    if (isFirstCall)
    {
        lbl_80e0f610->targetScale = 0.625f;
        lbl_80e0f610->curScale = 0.625f;
    }
    if (lbl_80e0f610->flag == 0 && lit == 0)
    {
        lbl_80e0f610->targetScale = 0.625f;
    }
    else
    {
        lbl_80e0f610->targetScale = 0.15384616f;
    }
    lbl_80e0f610->curScale += 2.0f * (0.025f * (lbl_80e0f610->targetScale - lbl_80e0f610->curScale));
    if (lbl_80e0f610->curScale > 1.0f)
    {
        lbl_80e0f610->curScale = 1.0f;
    }
    if (!(*(u32 *)gp & 8))
    {
        dispEntry(11, 4, 1000.0f, func_80c76d10, NULL);
    }
    return 0;
}

s32 func_80c774c4(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    lbl_80e0f610->flag = evtGetValue(entry, entry->pCurData[0]);
    return EVT_RET_CONTINUE;
}

s32 func_80c774fc(void)
{
    u8 * mario = (u8 *)marioGetPtr();
    s32 lit = func_80061cd0(*(Vec3 *)(mario + 0x5c), 10000.0f);
    if (lbl_80e0f610->flag == 0 && lit == 0)
    {
        return 1;
    }
    if (__fabsf(lbl_80e0f610->curScale - lbl_80e0f610->targetScale) < 0.01f && lbl_80e0f610->targetScale < 0.2f)
    {
        return 0;
    }
    return 1;
}

s32 func_80c775b0(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    s32 mode = evtGetValue(entry, entry->pCurData[0]);
    u8 * cam = (u8 *)camGetPtr(5);
    marioGetPtr();
    u8 ** list = (u8 **)__memAlloc(1, 0x140);
    memset(list, 0, 0x140);

    Vec3 minPos;
    Vec3 maxPos;
    if (mode == 0)
    {
        minPos.x = *(f32 *)(cam + 0x168) + *(f32 *)(cam + 0xf8);
        minPos.y = *(f32 *)(cam + 0x16c) + *(f32 *)(cam + 0xf4);
        minPos.z = *(f32 *)(cam + 0x170) - 1000.0f;
        maxPos.x = *(f32 *)(cam + 0x168) + *(f32 *)(cam + 0xfc);
        maxPos.y = *(f32 *)(cam + 0x16c) + *(f32 *)(cam + 0xf0);
        maxPos.z = *(f32 *)(cam + 0x170) + 1000.0f;
    }
    else
    {
        minPos.x = -10000.0f;
        minPos.y = -10000.0f;
        minPos.z = -10000.0f;
        maxPos.x = 10000.0f;
        maxPos.y = 10000.0f;
        maxPos.z = 10000.0f;
    }

    minPos.x -= 1000.0f;
    maxPos.x += 1000.0f;
    func_801d0640(list, 0x50, 0, minPos, maxPos, 0, 0x1e);

    s32 i;
    for (i = 0; i < 0x50; i++)
    {
        if (list[i] != NULL)
        {
            u8 * npc = *(u8 **)(list[i] + 0x388);
            s32 id = *(s32 *)(npc + 0x4a0);
            if (id != 0x106 && id != 0x107 && id != 0x108)
            {
                *(u32 *)(npc + 8) |= 0x80;
                *(void **)(list[i] + 0x4c) = lbl_80439b70;
                *(u32 *)(*(u8 **)(list[i] + 0x388) + 0x574) = 0;
                func_801c7f68(0, *(u8 **)(list[i] + 0x388), 0x11, 0x63, 0, 0);
            }
        }
    }

    func_801d0640(list, 0x50, 1, minPos, maxPos, 0, 0x1e);

    for (i = 0; i < 0x50; i++)
    {
        if (list[i] != NULL)
        {
            func_801aaca4(*(u8 **)(list[i] + 0x388));
        }
    }

    __memFree(1, list);
    return EVT_RET_CONTINUE;
}

}
