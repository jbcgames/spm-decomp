#define GXLoadTexObj GXLoadTexObj_unused
#define GXSetTexCoordGen2 GXSetTexCoordGen2_unused
#define GXLoadTexMtxImm GXLoadTexMtxImm_unused
#define GXSetTevColorOp GXSetTevColorOp_unused
#define GXSetTevAlphaOp GXSetTevAlphaOp_unused
#define GXSetTevColorIn GXSetTevColorIn_unused
#define GXSetTevAlphaIn GXSetTevAlphaIn_unused
#define GXSetTevKColorSel GXSetTevKColorSel_unused
#define GXSetTevKColor GXSetTevKColor_unused
#define PSMTXConcat PSMTXConcat_unused
#define C_MTXLightOrtho C_MTXLightOrtho_unused
#define C_MTXLookAt C_MTXLookAt_unused
#include <common.h>
#include <evt_cmd.h>
#include <msl/math.h>
#include <msl/stdio.h>
#include <msl/string.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#undef PSMTXConcat
#undef C_MTXLightOrtho
#undef C_MTXLookAt
#undef GXLoadTexObj
#undef GXSetTexCoordGen2
#undef GXLoadTexMtxImm
#undef GXSetTevColorOp
#undef GXSetTevAlphaOp
#undef GXSetTevColorIn
#undef GXSetTevAlphaIn
#undef GXSetTevKColorSel
#undef GXSetTevKColor

#include <spm/effdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/hitdrv.h>
#include <spm/mario.h>
#include <spm/memory.h>
#include <spm/msgdrv.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct
{
    u32 mask;
    char * buf;
} Rel231SelectWork;

extern const char * lbl_80d61690[10];
extern const char * lbl_80d66614[];

extern void * func_8009738c(s32, f32, f32, f32, f32);
extern void func_800974f0(void *, s32, const char *);
extern void func_800974fc(void *);
extern void GXLoadTexObj(GXTexObj *, s32);
extern void GXSetTexCoordGen2(s32, s32, s32, s32, s32, s32);
extern void GXLoadTexMtxImm(Mtx34, s32, s32);
extern void GXSetTevColorOp(s32, s32, s32, s32, s32, s32);
extern void GXSetTevAlphaOp(s32, s32, s32, s32, s32, s32);
extern void GXSetTevColorIn(s32, s32, s32, s32, s32);
extern void GXSetTevAlphaIn(s32, s32, s32, s32, s32);
extern void GXSetTevKColorSel(s32, s32);
extern void GXSetTevKColor(s32, GXColor);
extern void effGetTexObj(s32, GXTexObj *);
extern void C_MTXLightOrtho(Mtx44, f32, f32, f32, f32, f32, f32, f32, f32);
extern void C_MTXLookAt(Mtx34, const Vec3 *, const Vec3 *, const Vec3 *);
extern void PSMTXConcat(const Mtx34, const Mtx34, Mtx34);
extern void func_8025115c(s32, f32, f32, f32);
extern void func_800952fc(void *, f32);
extern void * func_800a908c(s32, f32, f32, f32);
extern void func_800a91b8(void *, s32, const char *);
extern void func_800a91c4(void *, u8);
extern void func_80250900(s32, f32, f32, f32);
extern void func_802505a0(s32, f32, f32, f32);

s32 func_80c522d4(EvtEntry * entry, bool isFirstCall);
const char * func_80c52358(const char * animName);
void func_80c523c0(void * work, EvtEntry * entry);
s32 func_80c52738(EvtEntry * entry, bool isFirstCall);
s32 func_80c527cc(EvtEntry * entry, bool isFirstCall);
s32 func_80c52838(EvtEntry * entry, bool isFirstCall);
s32 func_80c528c0(EvtEntry * entry, bool isFirstCall);
s32 func_80c52a7c(EvtEntry * entry, bool isFirstCall);
s32 func_80c52bac(EvtEntry * entry, bool isFirstCall);
s32 func_80c52bfc(EvtEntry * entry, bool isFirstCall);
s32 func_80c52c68(EvtEntry * entry, bool isFirstCall);
s32 func_80c52d0c(EvtEntry * entry, bool isFirstCall);
s32 func_80c52d90(EvtEntry * entry, bool isFirstCall);
s32 func_80c52e14(EvtEntry * entry, bool isFirstCall);

s32 func_80c522d4(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    s32 flag = evtGetValue(entry, args[0]);
    void * eff;
    (void)isFirstCall;

    eff = func_8009738c(0, 0.0f, 0.0f, 0.0f, 1.0f);
    func_800974f0(eff, -1, "\x83\x7e\x83\x58\x83\x65\x81\x5b\x83\x8b");
    if (flag != 0)
    {
        func_800974fc(eff);
    }
    return EVT_RET_CONTINUE;
}

const char * func_80c52358(const char * animName)
{
    if ((s32)*(u8 *)((u8 *)marioGetPtr() + 0x38) == 1 && strcmp(animName, "S_1") == 0)
    {
        return "S_1B";
    }
    return animName;
}

void func_80c523c0(void * work, EvtEntry * entry)
{
    u8 * w = (u8 *)work;
    s32 mode = evtGetValue(entry, GW(5));
    Vec3 camPos = { 0.0f, 0.0f, 1.0f };
    Vec3 camUp = { 1.0f, 1.0f, 0.0f };
    Vec3 target = { 0.0f, 0.0f, 0.0f };
    s32 stage = *(s32 *)(w + 0x10);
    s32 texCoord = *(s32 *)(w + 0x18);
    s32 texMap = *(s32 *)(w + 0x14);

    if (mode == 0 || mode == 2)
    {
        GXTexObj texObj;
        Mtx34 texMtx;
        Mtx34 lookAtMtx;
        Mtx44 orthoMtx;
        s32 mtxId;

        effGetTexObj(0x22, &texObj);
        GXLoadTexObj(&texObj, texMap);
        C_MTXLightOrtho(orthoMtx, -2.0f, 2.0f, -2.0f, 2.0f, 0.5f, 0.5f,
                        (f32)(*(u32 *)((u8 *)gp + 0x14)) / 50.0f, 0.5f);
        C_MTXLookAt(lookAtMtx, &camPos, &camUp, &target);
        PSMTXConcat((const f32 (*)[4])orthoMtx, lookAtMtx, texMtx);

        mtxId = texMap * 3 + 30;
        GXSetTexCoordGen2(texCoord, 0, 0, mtxId, 0, 125);
        GXLoadTexMtxImm(texMtx, mtxId, 0);
        GXSetTevOrder((u8)stage, (u8)texCoord, (u32)texMap, 0xff);
        GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
        GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
        GXSetTevColorIn(stage, 8, 0, 14, 15);
        GXSetTevAlphaIn(stage, 7, 7, 7, 0);
        GXSetTevSwapMode((u8)stage, 0, 0);
        GXSetTevKColorSel(stage, 13);

        if (mode == 0)
        {
            f32 c = (f32)cos(1.5707964f * (f32)(*(u32 *)((u8 *)gp + 0x14)) / 30.0f);
            GXColor col = { 0, 0, 0, 0xFF };
            u8 v = (u8)((127.0f * (1.0f - c)) * 0.5f + 128.0f);
            col.r = v;
            col.g = v;
            col.b = v;
            GXSetTevKColor(1, col);
        }
        else
        {
            s32 val = evtGetValue(entry, GW(6));
            GXColor col = { 0, 0, 0, 0xFF };
            col.r = (u8)val;
            col.g = (u8)val;
            col.b = (u8)val;
            GXSetTevKColor(1, col);
        }

        stage++;
        texCoord++;
        texMap++;
    }
    else if (mode == 1)
    {
        if ((*(u32 *)((u8 *)gp + 0x14) % 30) < 15)
        {
            GXSetTevColorIn((stage - 1), 15, 15, 15, 15);
        }
        else
        {
            GXSetTevColorIn((stage - 1), 15, 15, 15, 12);
        }
    }

    *(s32 *)(w + 0x10) = stage;
    *(s32 *)(w + 0x18) = texCoord;
    *(s32 *)(w + 0x14) = texMap;
}

s32 func_80c52738(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    f32 x = evtGetFloat(entry, args[0]);
    f32 y = evtGetFloat(entry, args[1]);
    f32 z = evtGetFloat(entry, args[2]);
    (void)isFirstCall;

    func_8025115c(0, x, y, z);
    spsndSFXOn("SFX_EVT_SANDEL_OUEN1");
    return EVT_RET_CONTINUE;
}

s32 func_80c527cc(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    f32 val = evtGetFloat(entry, args[1]);
    (void)isFirstCall;

    func_800952fc(effNameToPtr(name), val);
    return EVT_RET_CONTINUE;
}

s32 func_80c52838(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    Rel231SelectWork * wp = (Rel231SelectWork *)__memAlloc(HEAP_MAP, sizeof(Rel231SelectWork));
    (void)isFirstCall;

    memset(wp, 0, sizeof(Rel231SelectWork));
    wp->mask = 0;
    wp->buf = (char *)__memAlloc(HEAP_MAP, 0x8000);
    evtSetValue(entry, args[0], (s32)wp);
    return EVT_RET_CONTINUE;
}

s32 func_80c528c0(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    Rel231SelectWork * wp = (Rel231SelectWork *)evtGetValue(entry, args[0]);
    s32 count = 0;
    s32 i;
    (void)isFirstCall;

    for (i = 0; i < 10; i++)
    {
        if ((wp->mask & (1 << i)) == 0)
        {
            count++;
        }
    }

    sprintf(wp->buf, "<select 0 -1 410 %d>", (count * 36 + 40) / 2);

    for (i = 0; i < 10; i++)
    {
        if ((wp->mask & (1 << i)) == 0)
        {
            strcat(wp->buf, "\n");
            strcat(wp->buf, msgSearch(lbl_80d61690[i]));
        }
    }

    evtSetValue(entry, args[1], (s32)wp->buf);
    return EVT_RET_CONTINUE;
}

s32 func_80c52a7c(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    Rel231SelectWork * wp = (Rel231SelectWork *)evtGetValue(entry, args[0]);
    s32 sel = evtGetValue(entry, args[1]);
    s32 idx = 0;
    s32 i;
    (void)isFirstCall;

    for (i = 0; i < 10; i++)
    {
        if ((wp->mask & (1 << i)) == 0)
        {
            if (idx == sel)
            {
                break;
            }
            idx++;
        }
    }

    wp->mask |= (1 << i);
    evtSetValue(entry, args[2], i);
    return EVT_RET_CONTINUE;
}

s32 func_80c52bac(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    Rel231SelectWork * wp = (Rel231SelectWork *)evtGetValue(entry, args[0]);
    (void)isFirstCall;

    __memFree(HEAP_MAP, wp->buf);
    __memFree(HEAP_MAP, wp);
    return EVT_RET_CONTINUE;
}

s32 func_80c52bfc(EvtEntry * entry, bool isFirstCall)
{
    void * eff;
    (void)entry;
    (void)isFirstCall;

    eff = func_800a908c(0, 0.0f, 0.0f, 0.0f);
    func_800a91b8(eff, -1, "\x83\x7e\x83\x58\x83\x65\x81\x5b\x83\x8b");
    effSetName((EffEntry *)eff, "\x82\xcd\x82\xa6");
    return EVT_RET_CONTINUE;
}

s32 func_80c52c68(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    s32 val = evtGetValue(entry, args[0]);
    EffEntry * eff = effNameToPtr("\x82\xcd\x82\xa6");
    (void)isFirstCall;

    if (eff == NULL)
    {
        void * e = func_800a908c(0, 0.0f, 0.0f, 0.0f);
        func_800a91b8(e, -1, "\x83\x7e\x83\x58\x83\x65\x81\x5b\x83\x8b");
        effSetName((EffEntry *)e, "\x82\xcd\x82\xa6");
        eff = effNameToPtr("\x82\xcd\x82\xa6");
    }
    func_800a91c4(eff, (u8)val);
    return EVT_RET_CONTINUE;
}

s32 func_80c52d0c(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    f32 x = evtGetFloat(entry, args[0]);
    f32 y = evtGetFloat(entry, args[1]);
    f32 z = evtGetFloat(entry, args[2]);
    (void)isFirstCall;

    func_80250900(0, x, y, z);
    return EVT_RET_CONTINUE;
}

s32 func_80c52d90(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    f32 x = evtGetFloat(entry, args[0]);
    f32 y = evtGetFloat(entry, args[1]);
    f32 z = evtGetFloat(entry, args[2]);
    (void)isFirstCall;

    func_802505a0(0, x, y, z);
    return EVT_RET_CONTINUE;
}

s32 func_80c52e14(EvtEntry * entry, bool isFirstCall)
{
    const char ** p = lbl_80d66614;
    (void)entry;
    (void)isFirstCall;

    while (*p != NULL)
    {
        hitGrpAttrOn(0, *p, 0x10000000);
        p++;
    }
    return EVT_RET_CONTINUE;
}

#ifdef __cplusplus
}
#endif
