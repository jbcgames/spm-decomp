#define hudGetPos hudGetPos_unused
#define spsndSFXOff spsndSFXOff_unused
#define iconGetWidthHight iconGetWidthHight_unused
#define spsndSFXOn spsndSFXOn_unused
#define func_801318bc func_801318bc_unused
#define func_801317a0 func_801317a0_unused
#define func_80149680 func_80149680_unused
#define func_8012b090 func_8012b090_unused
#define func_80130e80 func_80130e80_unused
#define PSMTXConcat PSMTXConcat_unused
#define hitGetName hitGetName_unused
#include <common.h>
#include <evt_cmd.h>
#include <msl/math.h>
#include <msl/string.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#undef PSMTXConcat
#include <wii/os.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/hitdrv.h>
#undef hitGetName
#include <spm/hud.h>
#undef hudGetPos
#include <spm/icondrv.h>
#undef iconGetWidthHight
#include <spm/mario.h>
#undef func_801318bc
#undef func_801317a0
#undef func_80149680
#undef func_8012b090
#undef func_80130e80

#include <spm/memory.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#undef spsndSFXOn
#undef spsndSFXOff
#include <spm/system.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct
{
    s32 curRubee;
    s32 curDebt;
    s32 sfxId;
    s32 unk_0c;
} Rel245HudWork;

extern s32 spsndSFXOn(const char *);
extern void spsndSFXOff(s32);
extern void hudGetPos(f32 *, f32 *);
extern void iconGetWidthHight(u16 *, u16 *, u16);
extern void PSMTXConcat(const Mtx34, const Mtx34, Mtx34);
extern void func_802505a0(s32, f32, f32, f32);
extern void * func_800d0f58(s32, s32, f32, f32, f32, f32);
extern void func_800d10d0(void *, f32 *, f32 *, f32 *);
extern void func_800d109c(void *, f32, f32, f32);
extern void func_800d10f0(void *, f32);
extern f32 func_801318bc(void);
extern f32 func_801317a0(void);
extern s32 func_80149680(void);
extern s32 func_8016bba4(void);
extern s32 func_8012b090(void);
extern void func_800c9f60(s32, s32, s32, f32, f32, f32);
extern void * func_80130e80(s32);
extern const char * hitGetName(void *);

void func_80c52e64(u32 val);
u32 func_80c52ed8(void);
s32 func_80c52f50(EvtEntry * entry, bool isFirstCall);
s32 func_80c52fd4(EvtEntry * entry, bool isFirstCall);
void func_80c53074(u32 val);
u32 func_80c530e8(void);
s32 func_80c53160(EvtEntry * entry, bool isFirstCall);
s32 func_80c531e4(EvtEntry * entry, bool isFirstCall);
void func_80c53284(s32 camId, void * param);
s32 func_80c536cc(EvtEntry * entry, bool isFirstCall);
s32 func_80c53828(EvtEntry * entry, bool isFirstCall);
s32 func_80c53914(EvtEntry * entry, bool isFirstCall);
s32 func_80c53a6c(EvtEntry * entry, bool isFirstCall);
s32 func_80c53ae0(EvtEntry * entry, bool isFirstCall);
s32 func_80c53b64(EvtEntry * entry, bool isFirstCall);
s32 func_80c53fa4(EvtEntry * entry, bool isFirstCall);

void func_80c52e64(u32 val)
{
    evtSetValue(NULL, GSW(201), (s32)((val >> 24) & 0xFF));
    evtSetValue(NULL, GSW(202), (s32)((val >> 16) & 0xFF));
    evtSetValue(NULL, GSW(203), (s32)((val >> 8) & 0xFF));
    evtSetValue(NULL, GSW(204), (s32)(val & 0xFF));
}

u32 func_80c52ed8(void)
{
    u32 val = 0;
    val |= (u32)evtGetValue(NULL, GSW(201)) << 24;
    val |= (u32)evtGetValue(NULL, GSW(202)) << 16;
    val |= (u32)evtGetValue(NULL, GSW(203)) << 8;
    val |= (u32)evtGetValue(NULL, GSW(204));
    return val;
}

s32 func_80c52f50(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    u32 val = (u32)evtGetValue(entry, args[0]);
    (void)isFirstCall;

    func_80c52e64(val);
    return EVT_RET_CONTINUE;
}

s32 func_80c52fd4(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    (void)isFirstCall;

    evtSetValue(entry, args[0], (s32)func_80c52ed8());
    return EVT_RET_CONTINUE;
}

void func_80c53074(u32 val)
{
    evtSetValue(NULL, GSW(205), (s32)((val >> 24) & 0xFF));
    evtSetValue(NULL, GSW(206), (s32)((val >> 16) & 0xFF));
    evtSetValue(NULL, GSW(207), (s32)((val >> 8) & 0xFF));
    evtSetValue(NULL, GSW(208), (s32)(val & 0xFF));
}

u32 func_80c530e8(void)
{
    u32 val = 0;
    val |= (u32)evtGetValue(NULL, GSW(205)) << 24;
    val |= (u32)evtGetValue(NULL, GSW(206)) << 16;
    val |= (u32)evtGetValue(NULL, GSW(207)) << 8;
    val |= (u32)evtGetValue(NULL, GSW(208));
    return val;
}

s32 func_80c53160(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    u32 val = (u32)evtGetValue(entry, args[0]);
    (void)isFirstCall;

    func_80c53074(val);
    return EVT_RET_CONTINUE;
}

s32 func_80c531e4(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    (void)isFirstCall;

    evtSetValue(entry, args[0], (s32)func_80c530e8());
    return EVT_RET_CONTINUE;
}

void func_80c53284(s32 camId, void * param)
{
    Rel245HudWork * wp = (Rel245HudWork *)param;
    f32 hudX, hudY;
    u16 w0, h0, w1, h1;
    Mtx34 transMtx;
    Mtx34 scaleMtx;
    s32 target;
    s32 diff;

    camGetPtr(camId);

    target = (s32)func_80c530e8();
    if (wp->curRubee != target)
    {
        if (wp->sfxId == -1)
        {
            wp->sfxId = spsndSFXOn("SFX_EVT_REGISTER_COIN1");
        }
    }
    else
    {
        if (wp->sfxId != -1)
        {
            spsndSFXOff(wp->sfxId);
            spsndSFXOn("SFX_EVT_REGISTER_END1");
            wp->sfxId = -1;
        }
    }

    target = (s32)func_80c530e8();
    diff = target - wp->curRubee;
    if (diff != 0)
    {
        diff = diff / 10;
        if (diff == 0)
        {
            diff = (target > wp->curRubee) ? 1 : -1;
        }
    }
    wp->curRubee += diff;

    target = (s32)func_80c52ed8();
    diff = target - wp->curDebt;
    if (diff != 0)
    {
        diff = diff / 10;
        if (diff == 0)
        {
            diff = (target > wp->curDebt) ? 1 : -1;
        }
    }
    wp->curDebt += diff;

    hudGetPos(&hudX, &hudY);
    if ((*(u32 *)camGetPtr(11) & 0x10000000) != 0)
    {
        hudX += 75.0f;
    }

    u16 icons[8] = { 0x0157, 0x0158, 0x0158, 0x0159, 0x015A, 0x015B, 0x015C, 0x0158 };
    iconGetWidthHight(&w0, &h0, icons[0]);
    iconGetWidthHight(&w1, &h1, icons[*(s32 *)((u8 *)gp + 8)]);

    PSMTXTrans(transMtx, (100.0f + hudX) + (f32)(w0 - w1), 127.0f + hudY, 0.0f);
    {
        GXColor col = { 0xFF, 0xFF, 0xFF, 0xFF };
        iconDispGxCol(transMtx, 16, icons[*(s32 *)((u8 *)gp + 8)], col);
    }

    PSMTXTrans(transMtx, 140.0f + hudX, 133.0f + hudY, 0.0f);
    {
        GXColor col = { 0xFF, 0xFF, 0xFF, 0xFF };
        iconDispGxCol(transMtx, 16, 0x99, col);
    }

    PSMTXTrans(transMtx, 54.0f + (2.0f + (220.0f + hudX)), 133.0f + hudY, 0.0f);
    PSMTXScale(scaleMtx, 0.8f, 0.8f, 0.8f);
    PSMTXConcat(transMtx, scaleMtx, transMtx);
    {
        GXColor col = { 0xFF, 0xFF, 0xFF, 0xFF };
        iconNumberDispGx(transMtx, wp->curRubee, 7, 2, &col, 0);
    }
}

s32 func_80c536cc(EvtEntry * entry, bool isFirstCall)
{
    Rel245HudWork * wp;

    if (isFirstCall)
    {
        wp = (Rel245HudWork *)__memAlloc(HEAP_MAP, sizeof(Rel245HudWork));
        wp->curRubee = (s32)func_80c530e8();
        wp->curDebt = (s32)func_80c52ed8();
        wp->sfxId = -1;
        wp->unk_0c = -1;
        entry->tempS[0] = (s32)wp;
    }

    wp = (Rel245HudWork *)entry->tempS[0];
    if (evtGetValue(entry, GSW(0)) >= 85 && evtGetValue(entry, GSW(0)) < 87)
    {
        dispEntry(11, 4, 1000.0f, func_80c53284, wp);
    }
    return 0;
}

s32 func_80c53828(EvtEntry * entry, bool isFirstCall)
{
    u64 t = *(u64 *)((u8 *)gp + 0x120);
    (void)isFirstCall;

    evtSetValue(entry, GSW(210), (s32)((t >> 56) & 0xFF));
    evtSetValue(entry, GSW(211), (s32)((t >> 48) & 0xFF));
    evtSetValue(entry, GSW(212), (s32)((t >> 40) & 0xFF));
    evtSetValue(entry, GSW(213), (s32)((t >> 32) & 0xFF));
    evtSetValue(entry, GSW(214), (s32)((t >> 24) & 0xFF));
    evtSetValue(entry, GSW(215), (s32)((t >> 16) & 0xFF));
    evtSetValue(entry, GSW(216), (s32)((t >> 8) & 0xFF));
    evtSetValue(entry, GSW(217), (s32)(t & 0xFF));
    return EVT_RET_CONTINUE;
}

s32 func_80c53914(EvtEntry * entry, bool isFirstCall)
{
    u64 now = *(u64 *)((u8 *)gp + 0x120);
    u64 saved;
    u32 elapsedSec;
    (void)isFirstCall;

    saved = ((u64)(u32)evtGetValue(entry, GSW(210)) << 56)
          | ((u64)(u32)evtGetValue(entry, GSW(211)) << 48)
          | ((u64)(u32)evtGetValue(entry, GSW(212)) << 40)
          | ((u64)(u32)evtGetValue(entry, GSW(213)) << 32)
          | ((u64)evtGetValue(entry, GSW(214)) << 24)
          | ((u64)evtGetValue(entry, GSW(215)) << 16)
          | ((u64)evtGetValue(entry, GSW(216)) << 8)
          | ((u64)evtGetValue(entry, GSW(217)));

    elapsedSec = (u32)((now - saved) / (*(u32 *)0x800000F8 >> 2));
    if ((s32)elapsedSec > evtGetValue(entry, GSW(209)) * 10)
    {
        evtSetValue(entry, GSW(209), 0);
        return EVT_RET_CONTINUE;
    }
    return 0;
}

s32 func_80c53a6c(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    (void)isFirstCall;

    if (marioKeyOffChk() != 0 || marioCtrlOffChk() != 0)
    {
        evtSetValue(entry, args[0], 1);
    }
    else
    {
        evtSetValue(entry, args[0], 0);
    }
    return EVT_RET_CONTINUE;
}

s32 func_80c53ae0(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    f32 x = evtGetFloat(entry, args[0]);
    f32 y = evtGetFloat(entry, args[1]);
    f32 z = evtGetFloat(entry, args[2]);
    (void)isFirstCall;

    func_802505a0(0, x, y, z);
    return EVT_RET_CONTINUE;
}

s32 func_80c53b64(EvtEntry * entry, bool isFirstCall)
{
    f32 x = evtGetFloat(entry, LW(0));
    f32 y = evtGetFloat(entry, LW(1));
    f32 z = evtGetFloat(entry, LW(2));
    MarioWork * mp = marioGetPtr();
    Vec3 curPos;
    void * eff;
    s32 hit;

    if (isFirstCall)
    {
        Vec3 diff;
        Vec3 sfxPos;
        eff = func_800d0f58(0, 0, x, y, z, 1.0f);
        entry->tempS[0] = (s32)eff;
        entry->tempS[1] = 180;
        func_800d10d0(eff, &curPos.x, &curPos.y, &curPos.z);
        PSVECSubtract(&mp->position, &curPos, &diff);
        diff.y += 0.8f * func_801318bc();
        PSVECNormalize(&diff, &diff);
        PSVECScale(&diff, &diff, 2.0f);
        *(f32 *)&entry->tempS[2] = diff.x;
        *(f32 *)&entry->tempS[3] = diff.y;
        *(f32 *)&entry->tempS[4] = diff.z;
        sfxPos.x = x;
        sfxPos.y = y;
        sfxPos.z = z;
        spsndSFXOn_3D("SFX_MAP_RANTAN_FLY1", &sfxPos);
        entry->tempS[5] = 0;
    }

    if (marioChkKey() == 0 || marioCtrlOnChk() == 0)
    {
        return 0;
    }

    eff = (void *)entry->tempS[0];
    func_800d10d0(eff, &curPos.x, &curPos.y, &curPos.z);
    curPos.x += *(f32 *)&entry->tempS[2];
    curPos.y += *(f32 *)&entry->tempS[3];
    curPos.z += *(f32 *)&entry->tempS[4];
    if (curPos.z < -85.0f)
    {
        curPos.z = -85.0f;
    }
    if (entry->tempS[5] == 0)
    {
        func_800d109c(eff, curPos.x, curPos.y, curPos.z);
    }

    hit = 0;
    if (curPos.y > mp->position.y && curPos.y < mp->position.y + func_801318bc())
    {
        if (camCheck3d(CAM_ID_3D) != 0)
        {
            f32 r = func_801317a0();
            if (distABf(mp->position.x, mp->position.z, curPos.x, curPos.z) < r)
            {
                hit = 1;
            }
        }
        else
        {
            if (fabsf(mp->position.x - curPos.x) < func_801317a0())
            {
                hit = 1;
            }
        }
    }

    if (entry->tempS[1] < 16)
    {
        hit = 0;
    }
    if (marioChkKey() == 0 || marioCtrlOnChk() == 0)
    {
        hit = 0;
    }
    if (entry->tempS[5] != 0)
    {
        hit = 0;
    }

    if (hit != 0)
    {
        if (func_80149680() == 0 && func_8016bba4() == 0)
        {
            if (func_8012b090() != 0)
            {
                marioTakeDamage(&curPos, 0, 1);
            }
            effSoftDelete((EffEntry *)eff);
            return EVT_RET_CONTINUE;
        }

        if (func_80149680() != 0)
        {
            func_800c9f60(0, 0, 0,
                          0.5f * (curPos.x + mp->position.x),
                          0.5f * (curPos.y + mp->position.y),
                          0.5f * (curPos.z + mp->position.z));
        }
        if (func_8016bba4() != 0)
        {
            spsndSFXOn("SFX_F_COUNTER_REBOUND1");
        }
        entry->tempS[5] = 1;
        if (entry->tempS[1] > 32)
        {
            entry->tempS[1] = 32;
        }
    }

    if (entry->tempS[5] != 0)
    {
        entry->tempS[1] -= 2;
    }
    else
    {
        entry->tempS[1] -= 1;
    }

    if (entry->tempS[1] < 32)
    {
        func_800d10f0(eff, 0.03125f * (f32)entry->tempS[1]);
    }
    if (entry->tempS[1] < 0)
    {
        effSoftDelete((EffEntry *)eff);
        return EVT_RET_CONTINUE;
    }
    return 0;
}

s32 func_80c53fa4(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    const char * name1 = (const char *)evtGetValue(entry, args[0]);
    const char * name2 = (const char *)evtGetValue(entry, args[1]);
    f32 dx = evtGetFloat(entry, args[2]);
    f32 dy = evtGetFloat(entry, args[3]);
    f32 dz = evtGetFloat(entry, args[4]);
    u8 * p;
    (void)dy;
    (void)isFirstCall;

    p = (u8 *)func_80130e80(0);
    if (p == NULL)
    {
        return EVT_RET_CONTINUE;
    }
    if (*(void **)(p + 0x30) == NULL)
    {
        return EVT_RET_CONTINUE;
    }
    if (strcmp(name1, hitGetName(*(void **)(p + 0x30))) != 0
        && strcmp(name2, hitGetName(*(void **)(p + 0x30))) != 0)
    {
        return EVT_RET_CONTINUE;
    }
    *(f32 *)(p + 0x34) += dx;
    *(f32 *)(p + 0x3c) += dz;
    return EVT_RET_CONTINUE;
}

#ifdef __cplusplus
}
#endif
