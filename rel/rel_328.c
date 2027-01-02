#define func_80070790 func_80070790_unused
#define PSMTXScale PSMTXScale_unused
#define PSMTXTrans PSMTXTrans_unused
#define PSMTXConcat PSMTXConcat_unused
#define spsndSFXOn_3D spsndSFXOn_3D_unused
#define effSetName effSetName_unused
#define effDelete effDelete_unused
#define pausewinEntry pausewinEntry_unused
#define pausewinAppear pausewinAppear_unused
#define pausewinGetEntry pausewinGetEntry_unused
#define pausewinDelete pausewinDelete_unused
#define FontGetMessageWidth FontGetMessageWidth_unused
#define FontGetMessageWidthLine FontGetMessageWidthLine_unused
#define FontDrawStart_alpha FontDrawStart_alpha_unused
#define FontDrawMessageMtx FontDrawMessageMtx_unused
#define npcNameToPtr npcNameToPtr_unused
#define hitObjGetPos hitObjGetPos_unused
#define caseIdToPtr caseIdToPtr_unused
#define camCheck3d camCheck3d_unused
#define swByteGet swByteGet_unused
#define msgSearch msgSearch_unused
#define fairyGetEntries fairyGetEntries_unused
#define fairyGetNumExtra fairyGetNumExtra_unused
#define fairyGetNum fairyGetNum_unused
#define fairyIdToPtr fairyIdToPtr_unused
#define fairyGetExtra fairyGetExtra_unused
#define guideGetWork guideGetWork_unused
#define intplGetValue intplGetValue_unused
#define distABf distABf_unused
#define angleABf angleABf_unused

#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <msl/math.h>
#include <msl/string.h>

#undef PSMTXScale
#undef PSMTXTrans
#undef PSMTXConcat
#undef spsndSFXOn_3D
#undef effSetName
#undef effDelete
#undef pausewinEntry
#undef pausewinAppear
#undef pausewinGetEntry
#undef pausewinDelete
#undef FontGetMessageWidth
#undef FontGetMessageWidthLine
#undef FontDrawStart_alpha
#undef FontDrawMessageMtx
#undef npcNameToPtr
#undef hitObjGetPos
#undef caseIdToPtr
#undef camCheck3d
#undef swByteGet
#undef msgSearch
#undef fairyGetEntries
#undef fairyGetNumExtra
#undef fairyGetNum
#undef fairyIdToPtr
#undef fairyGetExtra
#undef guideGetWork
#undef intplGetValue
#undef distABf
#undef angleABf

#undef func_80070790

#ifdef __cplusplus
extern "C" {
#endif

extern void * caseIdToPtr(s32 id);
extern void hitObjGetPos(const char * name, Vec3 * out);
extern s32 camCheck3d(s32 camId);
extern f32 distABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern f32 func_801318bc(void);
extern void * guideGetWork(void);
extern u8 * fairyGetEntries(void);
extern s32 fairyGetNumExtra(void);
extern s32 fairyGetNum(void);
extern u8 * fairyIdToPtr(s32 id);
extern u8 * fairyGetExtra(void);
extern f32 intplGetValue(s32 mode, f32 min, f32 max, s32 step, s32 steps);
extern void func_80153978(s32 chr, s32 a, s32 * out0, s32 * out1, s32 * out2, s32 * out3, s32 b);
extern void * func_800af9d8(s32 a);
extern void func_800afaec(void * eff, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz);
extern void effSetName(void * eff, const char * name);
extern void effDelete(void * eff);
extern void * func_800a57c0(s32 type, f32 x, f32 y, f32 z, f32 scale);
extern u16 FontGetMessageWidth(const char * msg);
extern void FontGetMessageWidthLine(const char * msg, u16 * outLines);
extern void PSMTXScale(Mtx34 mtx, f32 x, f32 y, f32 z);
extern void PSMTXTrans(Mtx34 mtx, f32 x, f32 y, f32 z);
extern void PSMTXConcat(Mtx34 a, Mtx34 b, Mtx34 ab);
extern void FontDrawStart_alpha(u8 alpha);
extern void FontDrawMessageMtx(Mtx34 mtx, const char * msg);
extern s32 pausewinEntry(s32 a, f32 x, f32 y, f32 w, f32 h, s32 b, s32 c, s32 d, s32 e, void (*cb)(void *), s32 f, s32 g);
extern void pausewinAppear(s32 id);
extern u8 * pausewinGetEntry(s32 id);
extern void pausewinDelete(s32 id);
extern const char * msgSearch(const char * name);
extern s32 swByteGet(s32 id);
extern void spsndSFXOn_3D(const char * name, Vec3 * pos);
extern void func_800bd5d8(s32 a, f32 x, f32 y, f32 z);
extern void func_80070790(const char * name, Vec3 * outMin, Vec3 * outMax);
extern u8 * npcNameToPtr(const char * name);
extern void func_802550ec(s32 a, f32 x, f32 y, f32 z, f32 scale);

s32 func_80c59fac(EvtEntry * entry, bool isFirstCall);
s32 func_80c5a64c(EvtEntry * entry, bool isFirstCall);
s32 func_80c5a820(EvtEntry * entry, bool isFirstCall);
s32 func_80c5abd4(EvtEntry * entry, bool isFirstCall);
const char * func_80c5ac74(const char * name);
s32 func_80c5ace8(EvtEntry * entry, bool isFirstCall);
const char * func_80c5addc(s32 unused, const char * name);
s32 func_80c5ae50(EvtEntry * entry, bool isFirstCall);
void func_80c5aec0(void * win);
s32 func_80c5afe4(EvtEntry * entry, bool isFirstCall);
s32 func_80c5b0ec(EvtEntry * entry, bool isFirstCall);
s32 func_80c5b11c(EvtEntry * entry, bool isFirstCall);
s32 func_80c5b1c0(EvtEntry * entry, bool isFirstCall);
s32 func_80c5b2a4(EvtEntry * entry, bool isFirstCall);

s32 func_80c59fac(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    s32 mode = evtGetValue(entry, args[0]);
    u8 * mp = (u8 *)marioGetPtr();
    Vec3 center;
    f32 dist, ang;
    u8 * guide;
    u8 * fairies;
    s32 totalFairies;
    s32 i;
    (void)isFirstCall;

    if (mode == 0)
    {
        u8 * c = (u8 *)caseIdToPtr(*(s32 *)((u8 *)entry + 0x164));
        hitObjGetPos((const char *)(c + 8), &center);
    }
    else
    {
        hitObjGetPos((const char *)evtGetValue(entry, args[1]), &center);
    }

    if (camCheck3d(5) == 0)
    {
        dist = distABf(center.x, center.y, *(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x60));
        ang = angleABf(center.x, center.y, *(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x60)) - 90.0f;
    }
    else
    {
        dist = distABf(center.z, center.y, *(f32 *)(mp + 0x64), *(f32 *)(mp + 0x60));
        ang = angleABf(center.z, center.y, *(f32 *)(mp + 0x64), *(f32 *)(mp + 0x60)) - 90.0f;
    }

    dist += -dist * 0.02f;
    ang += 5.0f;
    if (ang > 360.0f)
    {
        ang -= 360.0f;
    }
    if (ang < 0.0f)
    {
        ang += 360.0f;
    }

    if (camCheck3d(5) == 0)
    {
        *(f32 *)(mp + 0x5c) = dist * (f32)cos(0.017453292f * ang) + center.x;
        *(f32 *)(mp + 0x60) = dist * (f32)sin(0.017453292f * ang) + center.y;
        *(f32 *)(mp + 0x64) = center.z;
    }
    else
    {
        *(f32 *)(mp + 0x5c) = center.x;
        *(f32 *)(mp + 0x64) = dist * (f32)cos(0.017453292f * ang) + center.z;
        *(f32 *)(mp + 0x60) = dist * (f32)sin(0.017453292f * ang) + center.y;
    }

    *(f32 *)(mp + 0xbc) += 0.01f * (0.01f - *(f32 *)(mp + 0xbc));
    *(f32 *)(mp + 0xc0) += 0.01f * (0.01f - *(f32 *)(mp + 0xc0));
    *(f32 *)(mp + 0xc4) += 0.01f * (0.01f - *(f32 *)(mp + 0xc4));
    *(f32 *)(mp + 0xa8) = 0.5f * func_801318bc();
    if (*(f32 *)(mp + 0x180) < 90.0f)
    {
        *(f32 *)(mp + 0xb8) += 10.0f;
    }
    else
    {
        *(f32 *)(mp + 0xb8) += -10.0f;
    }

    guide = (u8 *)guideGetWork();
    if (guide != NULL)
    {
        if (camCheck3d(5) == 0)
        {
            dist = distABf(center.x, center.y, *(f32 *)(guide + 0x40), *(f32 *)(guide + 0x44));
            ang = angleABf(center.x, center.y, *(f32 *)(guide + 0x40), *(f32 *)(guide + 0x44)) - 90.0f;
        }
        else
        {
            dist = distABf(center.z, center.y, *(f32 *)(guide + 0x48), *(f32 *)(guide + 0x44));
            ang = angleABf(center.z, center.y, *(f32 *)(guide + 0x48), *(f32 *)(guide + 0x44)) - 90.0f;
        }

        dist += -dist * 0.03f;
        ang += 4.0f;
        if (ang > 360.0f)
        {
            ang -= 360.0f;
        }
        if (ang < 0.0f)
        {
            ang += 360.0f;
        }

        if (camCheck3d(5) == 0)
        {
            *(f32 *)(guide + 0x40) = dist * (f32)cos(0.017453292f * ang) + center.x;
            *(f32 *)(guide + 0x44) = dist * (f32)sin(0.017453292f * ang) + center.y;
            *(f32 *)(guide + 0x48) = center.z;
        }
        else
        {
            *(f32 *)(guide + 0x40) = center.x;
            *(f32 *)(guide + 0x48) = dist * (f32)cos(0.017453292f * ang) + center.z;
            *(f32 *)(guide + 0x44) = dist * (f32)sin(0.017453292f * ang) + center.y;
        }

        *(f32 *)(guide + 0x64) += 0.01f * (0.01f - *(f32 *)(guide + 0x64));
        *(f32 *)(guide + 0x68) += 0.01f * (0.01f - *(f32 *)(guide + 0x68));
        *(f32 *)(guide + 0x6c) += 0.01f * (0.01f - *(f32 *)(guide + 0x6c));
    }

    fairies = fairyGetEntries();
    totalFairies = fairyGetNumExtra() + fairyGetNum();
    for (i = 0; i < totalFairies; i++)
    {
        if (camCheck3d(5) == 0)
        {
            dist = distABf(center.x, center.y, *(f32 *)(fairies + 0x48), *(f32 *)(fairies + 0x4c));
            ang = angleABf(center.x, center.y, *(f32 *)(fairies + 0x48), *(f32 *)(fairies + 0x4c)) - 90.0f;
        }
        else
        {
            dist = distABf(center.z, center.y, *(f32 *)(fairies + 0x50), *(f32 *)(fairies + 0x4c));
            ang = angleABf(center.z, center.y, *(f32 *)(fairies + 0x50), *(f32 *)(fairies + 0x4c)) - 90.0f;
        }

        dist += -dist * 0.04f;
        ang += 3.0f;
        if (ang > 360.0f)
        {
            ang -= 360.0f;
        }
        if (ang < 0.0f)
        {
            ang += 360.0f;
        }

        if (camCheck3d(5) == 0)
        {
            *(f32 *)(fairies + 0x48) = dist * (f32)cos(0.017453292f * ang) + center.x;
            *(f32 *)(fairies + 0x4c) = dist * (f32)sin(0.017453292f * ang) + center.y;
            *(f32 *)(fairies + 0x50) = center.z;
        }
        else
        {
            *(f32 *)(fairies + 0x48) = center.x;
            *(f32 *)(fairies + 0x50) = dist * (f32)cos(0.017453292f * ang) + center.z;
            *(f32 *)(fairies + 0x4c) = dist * (f32)sin(0.017453292f * ang) + center.y;
        }

        *(f32 *)(fairies + 0x80) += 0.01f * (0.01f - *(f32 *)(fairies + 0x80));
        *(f32 *)(fairies + 0x84) += 0.01f * (0.01f - *(f32 *)(fairies + 0x84));
        *(f32 *)(fairies + 0x88) += 0.01f * (0.01f - *(f32 *)(fairies + 0x88));
        *(f32 *)(fairies + 0x9c) = 10.0f * *(f32 *)(fairies + 0x84);
        if (*(f32 *)(fairies + 0x78) < 90.0f)
        {
            *(f32 *)(fairies + 0x94) += 10.0f;
        }
        else
        {
            *(f32 *)(fairies + 0x94) += -10.0f;
        }
        fairies += 0xd0;
    }

    return 0;
}

s32 func_80c5a64c(EvtEntry * entry, bool isFirstCall)
{
    u8 * mp = (u8 *)marioGetPtr();
    u8 * guide;
    u8 * fairies;
    s32 total;
    s32 i;
    (void)entry;
    (void)isFirstCall;

    *(f32 *)(mp + 0xbc) = 1.0f;
    *(f32 *)(mp + 0xc0) = 1.0f;
    *(f32 *)(mp + 0xc4) = 1.0f;
    *(f32 *)(mp + 0xa8) = 0.0f;
    *(f32 *)(mp + 0xb8) = 0.0f;

    guide = (u8 *)guideGetWork();
    if (guide != NULL)
    {
        *(f32 *)(guide + 0x64) = 1.0f;
        *(f32 *)(guide + 0x68) = 1.0f;
        *(f32 *)(guide + 0x6c) = 1.0f;
    }

    fairies = fairyGetEntries();
    total = fairyGetNum() + fairyGetNumExtra();
    for (i = 0; i < total; i++)
    {
        *(f32 *)(fairies + 0x80) = 1.0f;
        *(f32 *)(fairies + 0x84) = 1.0f;
        *(f32 *)(fairies + 0x88) = 1.0f;
        *(f32 *)(fairies + 0x9c) = 0.0f;
        *(f32 *)(fairies + 0x94) = 0.0f;
        fairies += 0xd0;
    }

    return EVT_RET_CONTINUE;
}

s32 func_80c5a820(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    s32 mode = evtGetValue(entry, args[0]);
    s32 fairyId = evtGetValue(entry, args[1]);
    const char * hitName = (const char *)evtGetValue(entry, args[2]);
    u8 * mp = (u8 *)marioGetPtr();
    u8 * guide = (u8 *)guideGetWork();
    u8 * fairy = (mode != 2) ? NULL : fairyIdToPtr(fairyId);
    f32 t, radius, ang, spin;
    Vec3 center;

    if (isFirstCall)
    {
        entry->tempS[0] = 0;
    }

    t = intplGetValue(11, 0.0f, 1000.0f, entry->tempS[0], 300) / 1000.0f;
    if (*(u32 *)(mp + 0x0) & 0x02000000)
    {
        radius = 35.0f * t;
    }
    else
    {
        radius = 55.0f * t;
    }

    ang = 3.0f * (360.0f * t) + 90.0f;
    spin = 6.0f * (360.0f * t);
    if (*(f32 *)(mp + 0x178) > 180.0f)
    {
        ang = 180.0f + ang;
    }

    hitObjGetPos(hitName, &center);
    if (!(*(u32 *)(mp + 0x0) & 0x02000000))
    {
        center.z = 0.0f;
    }

    switch (mode)
    {
        case 0:
            *(f32 *)(mp + 0xbc) = t;
            *(f32 *)(mp + 0xc0) = t;
            *(f32 *)(mp + 0xc4) = t;
            *(f32 *)(mp + 0xb8) = spin;
            *(f32 *)(mp + 0xa8) = 0.5f * func_801318bc();
            *(f32 *)(mp + 0x5c) = radius * (f32)sin(0.017453292f * ang) + center.x;
            { f32 c = (f32)cos(0.017453292f * ang); f32 h = func_801318bc(); *(f32 *)(mp + 0x60) = (radius * c + center.y) - 0.5f * h; }
            *(f32 *)(mp + 0x64) = 0.1f + center.z;
            break;
        case 1:
            *(f32 *)(guide + 0x64) = t;
            *(f32 *)(guide + 0x68) = t;
            *(f32 *)(guide + 0x6c) = t;
            *(f32 *)(guide + 0x40) = radius * (f32)sin(0.017453292f * ang) + center.x;
            *(f32 *)(guide + 0x44) = radius * (f32)cos(0.017453292f * ang) + center.y;
            *(f32 *)(guide + 0x48) = (0.1f + center.z) - 10.0f;
            break;
        case 2:
            *(f32 *)(fairy + 0x80) = t;
            *(f32 *)(fairy + 0x84) = t;
            *(f32 *)(fairy + 0x88) = t;
            *(f32 *)(fairy + 0x94) = spin;
            *(f32 *)(fairy + 0x9c) = 10.0f * t;
            *(f32 *)(fairy + 0x48) = radius * (f32)sin(0.017453292f * ang) + center.x;
            *(f32 *)(fairy + 0x4c) = radius * (f32)cos(0.017453292f * ang) + center.y;
            *(f32 *)(fairy + 0x50) = (0.1f + center.z) - 20.0f;
            break;
    }

    entry->tempS[0]++;
    if (entry->tempS[0] > 300)
    {
        switch (mode)
        {
            case 0:
                *(f32 *)(mp + 0xbc) = 1.0f;
                *(f32 *)(mp + 0xc0) = 1.0f;
                *(f32 *)(mp + 0xc4) = 1.0f;
                *(f32 *)(mp + 0xb8) = 0.0f;
                *(f32 *)(mp + 0xa8) = 0.0f;
                break;
            case 1:
                *(f32 *)(guide + 0x64) = 1.0f;
                *(f32 *)(guide + 0x68) = 1.0f;
                *(f32 *)(guide + 0x6c) = 1.0f;
                break;
            case 2:
                *(f32 *)(fairy + 0x80) = 1.0f;
                *(f32 *)(fairy + 0x84) = 1.0f;
                *(f32 *)(fairy + 0x88) = 1.0f;
                *(f32 *)(fairy + 0x94) = 0.0f;
                *(f32 *)(fairy + 0x9c) = 0.0f;
                break;
        }
        return EVT_RET_CONTINUE;
    }

    return 0;
}

s32 func_80c5abd4(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    s32 v0, v1, v2, v3;
    (void)isFirstCall;

    { s8 chr = *(s8 *)((u8 *)marioGetPtr() + 0x38); func_80153978(chr, 1, &v0, &v1, &v2, &v3, 1); }
    evtSetValue(entry, args[0], v0);
    evtSetValue(entry, args[1], v1);
    evtSetValue(entry, args[2], v2);
    evtSetValue(entry, args[3], v3);
    return EVT_RET_CONTINUE;
}

const char * func_80c5ac74(const char * name)
{
    if (strcmp(name, "T_1") == 0)
    {
        return "O_6";
    }
    if (strcmp(name, "S_1") != 0)
    {
        return name;
    }
    return "O_2B";
}

s32 func_80c5ace8(EvtEntry * entry, bool isFirstCall)
{
    u8 * mp = (u8 *)marioGetPtr();
    void * eff = func_800af9d8(0);
    f32 ox[4] = { 0.0f, 0.0f, 30.0f, 0.0f };
    f32 oy[4] = { 20.0f, 25.0f, 30.0f, 20.0f };
    s32 chr = *(s8 *)(mp + 0x38);
    (void)entry;
    (void)isFirstCall;

    func_800afaec(eff,
                  *(f32 *)(mp + 0x5c) + ox[chr],
                  *(f32 *)(mp + 0x60) + oy[chr],
                  50.0f + *(f32 *)(mp + 0x64),
                  50.0f, 50.0f, 50.0f);
    effSetName(eff, "eff");
    return EVT_RET_CONTINUE;
}

const char * func_80c5addc(s32 unused, const char * name)
{
    (void)unused;
    if (strcmp(name, "T_1") == 0 || strcmp(name, "S_1") == 0)
    {
        return "T_3";
    }
    return name;
}

s32 func_80c5ae50(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    u8 * extra = fairyGetExtra();
    void * eff;
    (void)isFirstCall;

    eff = func_800a57c0(0, *(f32 *)(extra + 0x48), 10.0f + *(f32 *)(extra + 0x4c), *(f32 *)(extra + 0x50), 1.0f);
    effSetName(eff, name);
    return EVT_RET_CONTINUE;
}

void func_80c5aec0(void * win)
{
    u8 * w = (u8 *)win;
    const char * msg = *(const char **)(w + 0x54);
    if (msg != NULL)
    {
        f32 msgW = (f32)FontGetMessageWidth(msg);
        f32 maxW = *(f32 *)(w + 0xc) - 30.0f;
        Mtx34 trans, scale;

        if (msgW > maxW)
        {
            PSMTXScale(scale, maxW / msgW, 1.0f, 1.0f);
            msgW = maxW;
        }
        else
        {
            PSMTXScale(scale, 1.0f, 1.0f, 1.0f);
        }

        PSMTXTrans(trans, 0.5f * (*(f32 *)(w + 0xc) - msgW) + *(f32 *)(w + 0x4), *(f32 *)(w + 0x8) - 12.0f, 0.0f);
        PSMTXConcat(trans, scale, trans);
        FontDrawStart_alpha((u8)*(u32 *)(w + 0x34));
        FontDrawMessageMtx(trans, *(const char **)(w + 0x54));
    }
}

s32 func_80c5afe4(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    s32 id = pausewinEntry(1, -170.0f, 110.0f, 340.0f, 60.0f, 0, 0, 0, 0, func_80c5aec0, 0, 0);
    u8 * win;
    const char * msg;
    u16 lines;
    f32 h, y;
    (void)isFirstCall;

    pausewinAppear(id);
    win = pausewinGetEntry(id);
    msg = msgSearch("stg4_1_028_0");
    *(const char **)(win + 0x54) = msg;
    FontGetMessageWidthLine(msg, &lines);
    h = (f32)((lines + 1) * 24 + 30);
    *(f32 *)(win + 0x10) = h;
    y = 140.0f + h;
    *(f32 *)(win + 0x8) = y;
    if (y > 200.0f)
    {
        *(f32 *)(win + 0x8) = 200.0f;
    }
    evtSetValue(entry, args[0], id);
    return EVT_RET_CONTINUE;
}

s32 func_80c5b0ec(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    (void)isFirstCall;
    pausewinDelete(evtGetValue(entry, args[0]));
    return EVT_RET_CONTINUE;
}

s32 func_80c5b11c(EvtEntry * entry, bool isFirstCall)
{
    s32 seq = swByteGet(0);
    Vec3 pos;
    (void)entry;
    (void)isFirstCall;

    if (seq < 0x87 || seq >= 0x88)
    {
        return EVT_RET_CONTINUE;
    }
    if (evtGetValue(NULL, (EvtVar)0xf8405d25) != 0)
    {
        return EVT_RET_CONTINUE;
    }

    hitObjGetPos("A3D_tamara_1", &pos);
    spsndSFXOn_3D("SFX_MAP_TAMARA_SOS1", &pos);
    func_800bd5d8(0, pos.x, pos.y, pos.z);
    return EVT_RET_CONTINUE;
}

s32 func_80c5b1c0(EvtEntry * entry, bool isFirstCall)
{
    Vec3 minPos, maxPos;
    void * eff;

    func_80070790("A3D_tamara_1", &minPos, &maxPos);
    if (isFirstCall)
    {
        eff = func_800af9d8(0);
        entry->tempS[0] = (s32)eff;
        func_800afaec(eff,
                      0.5f * (minPos.x + maxPos.x),
                      0.5f * (minPos.y + maxPos.y) - 0.5f * __fabsf(minPos.y - maxPos.y),
                      0.5f * (minPos.z + maxPos.z),
                      __fabsf(minPos.x - maxPos.x),
                      __fabsf(minPos.y - maxPos.y),
                      __fabsf(minPos.z - maxPos.z));
    }

    eff = (void *)entry->tempS[0];
    if (swByteGet(0) >= 0x88)
    {
        effDelete(eff);
        return EVT_RET_CONTINUE;
    }
    return 0;
}

s32 func_80c5b2a4(EvtEntry * entry, bool isFirstCall)
{
    u8 * npc = npcNameToPtr("\x83^\x83}\x83\x89");
    (void)entry;
    (void)isFirstCall;

    func_802550ec(0, *(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a4), *(f32 *)(npc + 0x2a8), 1.0f);
    return EVT_RET_CONTINUE;
}

#ifdef __cplusplus
}
#endif
