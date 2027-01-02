#include <common.h>
#include <evt_cmd.h>
#include <msl/string.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/filemgr.h>
#include <spm/fontmgr.h>
#include <spm/memory.h>
#include <spm/parse.h>
#include <spm/spmario.h>
#include <spm/system.h>
#include <wii/cx.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <wii/os.h>
#include <wii/vi.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Aa3_01Credit {
    u16 flags;
    u16 pad_02;
    s32 icon;
    char name[0x100];
    s32 delay;
    s32 position;
    f32 posY;
} Aa3_01Credit;

typedef struct Aa3_01Work {
    s32 num;
    Aa3_01Credit * credits;
    s32 nextIdx;
    u32 pad_0C;
    s64 lastTime;
    FileEntry * endingTpl;
    s32 imgState;
    u32 imgIdx;
    u32 pad_24;
    s64 imgTime;
    s32 imgAlpha;
    u8 flag_34;
    u8 pad_35[3];
    f32 speedScale;
    s32 region;
} Aa3_01Work;

extern Aa3_01Work * lbl_80f65880;
extern u8 creditsText[];

extern EffEntry * func_800af9d8(s32);
extern void func_800afaec(EffEntry *, f32, f32, f32, f32, f32, f32);
extern void func_802421f0(void);
extern void gxsubInit_Tpl(void * tpl);
extern void gxsubDrawTextureMtx(u32 idx, Mtx34 mtx, GXColor * color);
extern f32 intplGetValue(s32 mode, f32 start, f32 end, s32 step, s32 total);

s32 func_80c809a8(EvtEntry * entry, bool isFirstCall);
s32 func_80c80f84(EvtEntry * entry, bool isFirstCall);
void func_80c81454(s32 camId, void * param);
s32 func_80c816c8(EvtEntry * entry, bool isFirstCall);
s32 func_80c8170c(EvtEntry * entry, bool isFirstCall);
void func_80c81948(void);
s32 func_80c8194c(EvtEntry * entry, bool isFirstCall);
s32 func_80c81954(EvtEntry * entry, bool isFirstCall);
void func_80c819d4(s32 camId, void * param);
s32 func_80c81a68(EvtEntry * entry, bool isFirstCall);
s32 func_80c81e78(EvtEntry * entry, bool isFirstCall);

s32 func_80c809a8(EvtEntry * entry, bool isFirstCall)
{
    EvtScriptCode * args = entry->pCurData;
    s32 id = evtGetValue(entry, args[0]);
    EffEntry * eff;

    if (isFirstCall)
    {
        switch (id)
        {
            case 0:
                eff = func_800af9d8(5);
                func_800afaec(eff, -55.0f, -10.0f, 0.0f, 20.0f, 20.0f, 0.0f);
                break;
            case 1:
                eff = func_800af9d8(5);
                func_800afaec(eff, -35.0f, -10.0f, 100.0f, 20.0f, 20.0f, 0.0f);
                break;
            case 2:
                eff = func_800af9d8(5);
                func_800afaec(eff, -15.0f, -10.0f, 100.0f, 20.0f, 20.0f, 0.0f);
                break;
            case 3:
                eff = func_800af9d8(5);
                func_800afaec(eff, 15.0f, -10.0f, 0.0f, 20.0f, 20.0f, 0.0f);
                break;
            case 4:
                eff = func_800af9d8(5);
                func_800afaec(eff, 35.0f, -10.0f, 100.0f, 20.0f, 20.0f, 0.0f);
                break;
            case 5:
                eff = func_800af9d8(5);
                func_800afaec(eff, 55.0f, -10.0f, 100.0f, 20.0f, 20.0f, 0.0f);
                break;
            case 10:
                eff = func_800af9d8(5);
                func_800afaec(eff, -31.0f, -10.0f, 0.0f, 20.0f, 20.0f, 0.0f);
                break;
            case 11:
                eff = func_800af9d8(5);
                func_800afaec(eff, -10.0f, -10.0f, 100.0f, 20.0f, 20.0f, 0.0f);
                break;
            case 12:
                eff = func_800af9d8(5);
                func_800afaec(eff, 10.0f, -10.0f, 100.0f, 20.0f, 20.0f, 0.0f);
                break;
            case 13:
                eff = func_800af9d8(5);
                func_800afaec(eff, 31.0f, -10.0f, 100.0f, 20.0f, 20.0f, 0.0f);
                break;
            case 20:
                eff = func_800af9d8(5);
                func_800afaec(eff, -65.0f, -10.0f, 0.0f, 20.0f, 20.0f, 0.0f);
                break;
            case 21:
                eff = func_800af9d8(5);
                func_800afaec(eff, -53.0f, -10.0f, 100.0f, 20.0f, 20.0f, 0.0f);
                break;
            case 22:
                eff = func_800af9d8(5);
                func_800afaec(eff, -37.0f, -10.0f, 100.0f, 20.0f, 20.0f, 0.0f);
                break;
            case 23:
                eff = func_800af9d8(5);
                func_800afaec(eff, -12.0f, -10.0f, 100.0f, 20.0f, 20.0f, 0.0f);
                break;
            case 24:
                eff = func_800af9d8(5);
                func_800afaec(eff, 5.0f, -10.0f, 100.0f, 20.0f, 20.0f, 0.0f);
                break;
            case 25:
                eff = func_800af9d8(5);
                func_800afaec(eff, 19.0f, -10.0f, 100.0f, 20.0f, 20.0f, 0.0f);
                break;
            case 26:
                eff = func_800af9d8(5);
                func_800afaec(eff, 35.0f, -10.0f, 100.0f, 20.0f, 20.0f, 0.0f);
                break;
            case 27:
                eff = func_800af9d8(5);
                func_800afaec(eff, 50.0f, -10.0f, 100.0f, 20.0f, 20.0f, 0.0f);
                break;
            case 28:
                eff = func_800af9d8(5);
                func_800afaec(eff, 67.0f, -10.0f, 100.0f, 20.0f, 20.0f, 0.0f);
                break;
            case 30:
                eff = func_800af9d8(5);
                func_800afaec(eff, -22.0f, -10.0f, 100.0f, 20.0f, 20.0f, 0.0f);
                break;
            case 31:
                eff = func_800af9d8(5);
                func_800afaec(eff, 0.0f, -10.0f, 100.0f, 20.0f, 20.0f, 0.0f);
                break;
            case 32:
                eff = func_800af9d8(5);
                func_800afaec(eff, 22.0f, -10.0f, 100.0f, 20.0f, 20.0f, 0.0f);
                break;
        }
        entry->uw[1] = (s32)eff;
        entry->uw[0] = 180;
    }

    eff = (EffEntry *)entry->uw[1];
    if (--entry->uw[0] < 0)
    {
        effSoftDelete(eff);
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

s32 func_80c80f84(EvtEntry * entry, bool isFirstCall)
{
    (void)entry;
    (void)isFirstCall;
    CXParsedHeader hdr;
    Aa3_01Credit * cp;
    void * buf;
    s32 totalDelay;

    hdr = CXGetCompressionHeader(creditsText);
    buf = __memAlloc(HEAP_MAP, hdr.decompSize);
    CXUncompressLZ(creditsText, buf);
    parseInit((char *)buf, hdr.decompSize);

    lbl_80f65880 = (Aa3_01Work *)__memAlloc(HEAP_MAP, sizeof(Aa3_01Work));
    lbl_80f65880->num = 192;
    lbl_80f65880->credits = (Aa3_01Credit *)__memAlloc(HEAP_MAP, lbl_80f65880->num * sizeof(Aa3_01Credit));
    memset(lbl_80f65880->credits, 0, lbl_80f65880->num * sizeof(Aa3_01Credit));
    lbl_80f65880->num = 0;

    totalDelay = 0;
    cp = lbl_80f65880->credits;
    switch (gp->language)
    {
        case 0:
            while (parsePush("<credit_JP>"))
            {
                parseTagGet1("<icon>", PARSE_VALUE_TYPE_INT, &cp->icon);
                parseTagGet1("<name>", PARSE_VALUE_TYPE_1, cp->name);
                parseTagGet1("<delay>", PARSE_VALUE_TYPE_INT, &cp->delay);
                parseTagGet1("<position>", PARSE_VALUE_TYPE_INT, &cp->position);
                cp->posY = -250.0f;
                totalDelay += cp->delay;
                cp++;
                lbl_80f65880->num++;
                if (!(lbl_80f65880->num < 192))
                {
                    __assert2("aa3_01.c", 0x12f, "wp->num < CREDIT_MAX", "\x90l\x82\xaa\x82\xa8\x82\xa8\x82\xa2\x82\xc5\x82\xb7");
                }
                parsePopNext();
            }
            parsePop();
            break;

        case 1:
            while (parsePush("<credit_US>"))
            {
                parseTagGet1("<icon>", PARSE_VALUE_TYPE_INT, &cp->icon);
                parseTagGet1("<name>", PARSE_VALUE_TYPE_1, cp->name);
                parseTagGet1("<delay>", PARSE_VALUE_TYPE_INT, &cp->delay);
                parseTagGet1("<position>", PARSE_VALUE_TYPE_INT, &cp->position);
                cp->posY = -250.0f;
                totalDelay += cp->delay;
                cp++;
                lbl_80f65880->num++;
                if (!(lbl_80f65880->num < 192))
                {
                    __assert2("aa3_01.c", 0x140, "wp->num < CREDIT_MAX", "\x90l\x82\xaa\x82\xa8\x82\xa8\x82\xa2\x82\xc5\x82\xb7");
                }
                parsePopNext();
            }
            parsePop();
            break;

        default:
            while (parsePush("<credit_EU>"))
            {
                parseTagGet1("<icon>", PARSE_VALUE_TYPE_INT, &cp->icon);
                parseTagGet1("<name>", PARSE_VALUE_TYPE_1, cp->name);
                parseTagGet1("<delay>", PARSE_VALUE_TYPE_INT, &cp->delay);
                parseTagGet1("<position>", PARSE_VALUE_TYPE_INT, &cp->position);
                if (strcmp(cp->name, "Sven Potzl") == 0)
                    strcpy(cp->name, "Sven P\xf6tzl");
                if (strcmp(cp->name, "Araceli Mazon ") == 0)
                    strcpy(cp->name, "Araceli Maz\xf3n");
                if (strcmp(cp->name, "Daniel Herron") == 0)
                    strcpy(cp->name, "Daniel Herr\xf3n");
                if (strcmp(cp->name, "Ruben Aragon") == 0)
                    strcpy(cp->name, "Rub\xe9n Arag\xf3n");
                if (strcmp(cp->name, "Ana Maria Lopez") == 0)
                    strcpy(cp->name, "Ana Mar\xed" "a L\xf3pez");
                if (strcmp(cp->name, "Angel Moreno") == 0)
                    strcpy(cp->name, "\xc1ngel Moreno");
                if (strcmp(cp->name, "Timothee Aouille") == 0)
                    strcpy(cp->name, "Timoth\xe9" "e Aouill\xe9");
                if (strcmp(cp->name, "Raphael Jacobsen") == 0)
                    strcpy(cp->name, "Rapha\xebl Jacobsen");
                if (strcmp(cp->name, "Renaud Gallego") == 0)
                    strcpy(cp->name, "Renaud Gall\xe9go");
                cp->posY = -250.0f;
                totalDelay += cp->delay;
                cp++;
                lbl_80f65880->num++;
                if (!(lbl_80f65880->num < 192))
                {
                    __assert2("aa3_01.c", 0x16c, "wp->num < CREDIT_MAX", "\x90l\x82\xaa\x82\xa8\x82\xa8\x82\xa2\x82\xc5\x82\xb7");
                }
                parsePopNext();
            }
            parsePop();
            break;
    }

    __memFree(HEAP_MAP, buf);
    lbl_80f65880->speedScale = (f32)totalDelay / 187060.0f;
    lbl_80f65880->region = gp->language;
    lbl_80f65880->flag_34 = 0;
    func_802421f0();
    ((void (*)(s32))VISetTimeToDimming)(1);
    return EVT_RET_CONTINUE;
}

void func_80c81454(s32 camId, void * param)
{
    (void)camId;
    (void)param;
    GXColor color = { 0xFF, 0xFF, 0xFF, 0xFF };
    Aa3_01Credit * cp;
    s32 i;
    Mtx34 transMtx;
    Mtx34 scaleMtx;

    FontDrawStart();
    FontDrawEdge();
    FontDrawColor(&color);

    cp = lbl_80f65880->credits;
    for (i = 0; i < lbl_80f65880->num; i++, cp++)
    {
        if (cp->flags & 1)
        {
            if (!(cp->flags & 2) || (cp->flags & 4))
            {
                f32 scale = (cp->icon != 0) ? 0.7f : 1.0f;
                f32 posY = (cp->flags & 4) ? 50.0f : cp->posY;
                f32 maxWidth = 260.0f - 30.0f;
                f32 msgWidth = scale * (f32)FontGetMessageWidth(cp->name);

                if (cp->position != 0 && msgWidth > maxWidth)
                {
                    PSMTXTrans(transMtx, -maxWidth * 0.5f + 260.0f * 0.5f * (f32)cp->position, posY, 0.0f);
                    PSMTXScale(scaleMtx, scale * maxWidth / msgWidth, scale, scale);
                }
                else
                {
                    PSMTXTrans(transMtx, -msgWidth * 0.5f + 260.0f * 0.5f * (f32)cp->position, posY, 0.0f);
                    PSMTXScale(scaleMtx, scale, scale, scale);
                }
                ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(transMtx, scaleMtx, transMtx);
                FontDrawMessageMtx(transMtx, cp->name);
            }
        }
    }
}

s32 func_80c816c8(EvtEntry * entry, bool isFirstCall)
{
    (void)entry;
    (void)isFirstCall;
    dispEntry(11, 4, 0.0f, func_80c81454, NULL);
    return EVT_RET_BLOCK_WEAK;
}

s32 func_80c8170c(EvtEntry * entry, bool isFirstCall)
{
    (void)entry;
    f32 speedScale = lbl_80f65880->speedScale;
    Aa3_01Credit * cp;
    s32 i;

    if (isFirstCall)
    {
        lbl_80f65880->nextIdx = 0;
        lbl_80f65880->lastTime = gp->time;
    }

    if (lbl_80f65880->nextIdx < lbl_80f65880->num)
    {
        cp = &lbl_80f65880->credits[lbl_80f65880->nextIdx];
        if (speedScale * (f32)((s64)(gp->time - lbl_80f65880->lastTime) / ((*(u32 *)0x800000F8 >> 2) / 1000)) > (f32)cp->delay)
        {
            cp->flags |= 1;
            lbl_80f65880->lastTime = gp->time;
            lbl_80f65880->nextIdx++;
        }
    }

    cp = lbl_80f65880->credits;
    for (i = 0; i < lbl_80f65880->num; i++, cp++)
    {
        if ((cp->flags & 1) && !(cp->flags & 2))
        {
            cp->posY += 0.5f * speedScale * gp->gameSpeed;
            if (i == lbl_80f65880->num - 1 && cp->posY > 50.0f)
            {
                cp->flags |= 4;
            }
            if (cp->posY > 350.0f)
            {
                cp->flags |= 2;
            }
        }
    }

    cp = lbl_80f65880->credits;
    for (i = 0; i < lbl_80f65880->num; i++, cp++)
    {
        if (!(cp->flags & 2))
        {
            break;
        }
    }
    if (i >= lbl_80f65880->num)
    {
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

void func_80c81948(void)
{
}

s32 func_80c8194c(EvtEntry * entry, bool isFirstCall)
{
    (void)entry;
    (void)isFirstCall;
    return EVT_RET_CONTINUE;
}

s32 func_80c81954(EvtEntry * entry, bool isFirstCall)
{
    (void)entry;
    (void)isFirstCall;
    if (!fileAsyncf(4, NULL, "%s/ending.tpl", getSpmarioDVDRoot()))
    {
        return EVT_RET_BLOCK_WEAK;
    }
    lbl_80f65880->endingTpl = fileAllocf(4, "%s/ending.tpl", getSpmarioDVDRoot());
    return EVT_RET_CONTINUE;
}

void func_80c819d4(s32 camId, void * param)
{
    (void)camId;
    (void)param;
    Mtx34 mtx;
    GXColor color = { 0xFF, 0xFF, 0xFF, 0x00 };

    color.a = (u8)lbl_80f65880->imgAlpha;
    PSMTXIdentity(mtx);
    gxsubInit_Tpl((*(void **)*(void **)((u8 *)lbl_80f65880->endingTpl + 0xa4)));
    gxsubDrawTextureMtx(lbl_80f65880->imgIdx, mtx, &color);
}

s32 func_80c81a68(EvtEntry * entry, bool isFirstCall)
{
    (void)entry;
    s32 elapsed;

    if (isFirstCall)
    {
        lbl_80f65880->imgIdx = 0;
        lbl_80f65880->imgTime = gp->time;
        lbl_80f65880->imgState = 0;
        lbl_80f65880->imgAlpha = 0;
    }

    switch (lbl_80f65880->imgState)
    {
        case 0:
            if (((s64)(gp->time - lbl_80f65880->imgTime) / ((*(u32 *)0x800000F8 >> 2) / 1000)) > 5000)
            {
                lbl_80f65880->imgIdx = 0;
                lbl_80f65880->imgTime = gp->time;
                lbl_80f65880->imgState++;
            }
            break;

        case 1:
            elapsed = (s32)(((s64)(gp->time - lbl_80f65880->imgTime) / ((*(u32 *)0x800000F8 >> 2) / 1000)));
            if (elapsed > 1500)
            {
                elapsed = 1500;
            }
            lbl_80f65880->imgAlpha = (s32)intplGetValue(11, 0.0f, 255.0f, elapsed, 1500);
            if (elapsed >= 1500)
            {
                lbl_80f65880->imgTime = gp->time;
                lbl_80f65880->imgState++;
            }
            break;

        case 2:
            elapsed = (s32)(((s64)(gp->time - lbl_80f65880->imgTime) / ((*(u32 *)0x800000F8 >> 2) / 1000)));
            if (elapsed > 3000)
            {
                elapsed = 3000;
            }
            if (elapsed >= 3000)
            {
                lbl_80f65880->imgTime = gp->time;
                lbl_80f65880->imgState++;
            }
            break;

        case 3:
            elapsed = (s32)(((s64)(gp->time - lbl_80f65880->imgTime) / ((*(u32 *)0x800000F8 >> 2) / 1000)));
            if (elapsed > 1500)
            {
                elapsed = 1500;
            }
            lbl_80f65880->imgAlpha = (s32)intplGetValue(11, 255.0f, 0.0f, elapsed, 1500);
            if (elapsed >= 1500)
            {
                lbl_80f65880->imgTime = gp->time;
                lbl_80f65880->imgState++;
            }
            break;

        case 4:
            elapsed = (s32)(((s64)(gp->time - lbl_80f65880->imgTime) / ((*(u32 *)0x800000F8 >> 2) / 1000)));
            if (elapsed > 1000)
            {
                elapsed = 1000;
            }
            if (elapsed >= 1000)
            {
                lbl_80f65880->imgIdx++;
                if (lbl_80f65880->imgIdx < *(u32 *)((u8 *)(*(void **)*(void **)((u8 *)lbl_80f65880->endingTpl + 0xa4)) + 4))
                {
                    lbl_80f65880->imgTime = gp->time;
                    lbl_80f65880->imgState = 1;
                }
                else
                {
                    fileFree(lbl_80f65880->endingTpl);
                    return EVT_RET_CONTINUE;
                }
            }
            break;
    }

    dispEntry(11, 4, 1000.0f, func_80c819d4, NULL);
    return EVT_RET_BLOCK_WEAK;
}

s32 func_80c81e78(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtScriptCode * args = entry->pCurData;
    evtSetValue(entry, args[0], lbl_80f65880->region);
    return EVT_RET_CONTINUE;
}

#ifdef __cplusplus
}
#endif
