#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/spmario.h>
#include <spm/mario.h>
#include <spm/msgdrv.h>
#include <spm/npcdrv.h>
#include <spm/camdrv.h>
#include <spm/hitdrv.h>
#include <msl/string.h>

extern "C" {

extern void * evtNpcNameToPtr(EvtEntry * entry, const char * name);
extern void func_800b6738(void);
extern void * func_8009738c(s32 type, f32 x, f32 y, f32 z, f32 scale);
extern void func_800974f0(void * ptr, s32 a1, s32 a2);
extern void func_800974fc(void * ptr);
extern void * func_80130e80(s32 idx);

typedef struct {
    u8 pad[0x0c];
    const u8 * lower_map_ptr;
    const u8 * upper_map_ptr;
} Rel16CtypeCmpt;

typedef struct {
    u8 pad[0x38];
    const Rel16CtypeCmpt * ctype_cmpt_ptr;
} Rel16Locale;

extern Rel16Locale lbl_804e9570;
extern const char * lbl_80da35b0[];
extern u8 lbl_80da1f30[];
extern s32 lbl_80daac18[];
extern s32 lbl_80f64f90[25];
extern u32 lbl_80f64ff4;

static inline int rel16_toupper(int c)
{
    return (c < 0 || c >= 0x100) ? c : (int)lbl_804e9570.ctype_cmpt_ptr->upper_map_ptr[c];
}

static inline int rel16_tolower(int c)
{
    return (c < 0 || c >= 0x100) ? c : (int)lbl_804e9570.ctype_cmpt_ptr->lower_map_ptr[c];
}


s32 func_80c5c748(EvtEntry * entry, bool isFirstCall);
s32 func_80c5c7fc(EvtEntry * entry, bool isFirstCall);
s32 func_80c5c9a0(EvtEntry * entry, bool isFirstCall);
s32 func_80c5ca40(EvtEntry * entry, bool isFirstCall);
s32 func_80c5cabc(EvtEntry * entry, bool isFirstCall);
const char * func_80c5cb10(const char * name);
const char * func_80c5cb78(const char * name);
s32 func_80c5cc34(EvtEntry * entry, bool isFirstCall);
s32 func_80c5ccb4(EvtEntry * entry, bool isFirstCall);
s32 func_80c5ccd8(EvtEntry * entry, bool isFirstCall);
s32 func_80c5cd44(EvtEntry * entry, bool isFirstCall);
s32 func_80c5cde0(EvtEntry * entry, bool isFirstCall);
s32 func_80c5ce34(EvtEntry * entry, bool isFirstCall);
s32 func_80c5ce78(EvtEntry * entry, bool isFirstCall);
s32 func_80c5d004(EvtEntry * entry, bool isFirstCall);

s32 func_80c5c748(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    char * str = (char *)evtGetValue(entry, entry->pCurData[0]);
    const char * sp = "\x81\x40";
    if (str == NULL)
    {
        return EVT_RET_CONTINUE;
    }

    s32 i = (s32)strlen(str) - 2;
    for (; i >= 0; i -= 2)
    {
        if (str[i] != sp[0] || str[i + 1] != sp[1])
        {
            break;
        }
        str[i] = '\0';
    }
    return EVT_RET_CONTINUE;
}

s32 func_80c5c7fc(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * input = (const char *)evtGetValue(entry, args[0]);
    const char * target = msgSearch("stg5_1_092_01");
    s32 matched = 0;

    if (gp->language == 1 || gp->language == 2)
    {
        char buf[64];
        u32 i;
        strncpy(buf, target, sizeof(buf));
        buf[sizeof(buf) - 1] = '\0';

        for (i = 0; i < strlen(buf); i++)
        {
            buf[i] = (char)rel16_toupper(buf[i]);
        }
        if (strcmp(input, buf) == 0)
        {
            matched = 1;
        }
        else
        {
            for (i = 0; i < strlen(buf); i++)
            {
                buf[i] = (char)rel16_tolower(buf[i]);
            }
            if (strcmp(input, buf) == 0)
            {
                matched = 1;
            }
        }
    }
    else
    {
        if (strcmp(input, target) == 0)
        {
            matched = 1;
        }
    }

    evtSetValue(entry, args[1], matched);
    return EVT_RET_CONTINUE;
}

s32 func_80c5c9a0(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 val = evtGetValue(entry, args[1]);
    u8 * npc = (u8 *)evtNpcNameToPtr(entry, name);
    *(f32 *)(npc + 0xc4) = (f32)val;
    *(f32 *)(npc + 0xec) *= -1.0f;
    return EVT_RET_CONTINUE;
}

s32 func_80c5ca40(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    s32 idx = evtGetValue(entry, entry->pCurData[0]);
    mapObjFlagOff(0, lbl_80da35b0[idx], 1);
    s32 prev = idx - 1;
    if (prev < 0)
    {
        prev = 7;
    }
    mapObjFlagOn(0, lbl_80da35b0[prev], 1);
    return EVT_RET_CONTINUE;
}

s32 func_80c5cabc(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    const char * name = (const char *)evtGetValue(entry, entry->pCurData[0]);
    u8 * npc = (u8 *)evtNpcNameToPtr(entry, name);
    *(f32 *)(npc + 0x3c8) = 90.0f;
    return EVT_RET_CONTINUE;
}

const char * func_80c5cb10(const char * name)
{
    if ((s32)*(u8 *)((u8 *)marioGetPtr() + 0x38) == 1)
    {
        if (strcmp(name, "S_1") == 0)
        {
            return "S_1B";
        }
    }
    return name;
}

const char * func_80c5cb78(const char * name)
{
    switch (*(s8 *)((u8 *)marioGetPtr() + 0x38))
    {
        case 1:
            if (strcmp(name, "S_1") == 0)
            {
                return "S_1B";
            }
            break;
        case 2:
            if (strcmp(name, "S_1") == 0)
            {
                return "S_1C";
            }
            if (strcmp(name, "T_1") == 0)
            {
                return "T_1C";
            }
            break;
    }
    return name;
}

s32 func_80c5cc34(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtVar * args = entry->pCurData;
    u32 idx = (u32)evtGetValue(entry, args[0]);
    if (idx >= 3)
    {
        evtSetValue(entry, args[1], 0);
        return EVT_RET_CONTINUE;
    }
    evtSetValue(entry, args[1], *(s32 *)(lbl_80da1f30 + idx * 0x20 + 8));
    return EVT_RET_CONTINUE;
}

s32 func_80c5ccb4(EvtEntry * entry, bool isFirstCall)
{
    (void)entry;
    (void)isFirstCall;
    func_800b6738();
    return EVT_RET_CONTINUE;
}

s32 func_80c5ccd8(EvtEntry * entry, bool isFirstCall)
{
    (void)entry;
    (void)isFirstCall;
    *(f32 *)((u8 *)npcNameToPtr("buka1") + 0x3c8) = 0.0f;
    *(f32 *)((u8 *)npcNameToPtr("buka2") + 0x3c8) = 0.0f;
    return EVT_RET_CONTINUE;
}

s32 func_80c5cd44(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 a0 = evtGetValue(entry, args[0]);
    s32 a1 = evtGetValue(entry, args[1]);
    void * p = func_8009738c(0, 0.0f, 0.0f, 0.0f, 1.0f);
    func_800974f0(p, -1, a0);
    if (a1 != 0)
    {
        func_800974fc(p);
    }
    return EVT_RET_CONTINUE;
}

s32 func_80c5cde0(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtVar * args = entry->pCurData;
    u32 flags = *(u32 *)camGetPtr(11);
    evtSetValue(entry, args[0], (s32)((flags >> 28) & 1));
    return EVT_RET_CONTINUE;
}

s32 func_80c5ce34(EvtEntry * entry, bool isFirstCall)
{
    (void)entry;
    (void)isFirstCall;
    s32 i, j;
    for (i = 0; i < 5; i++)
    {
        for (j = 0; j < 5; j++)
        {
            lbl_80f64f90[i * 5 + j] = -1;
        }
    }
    lbl_80f64ff4 = 0;
    return EVT_RET_CONTINUE;
}

s32 func_80c5ce78(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 val = evtGetValue(entry, args[0]);
    lbl_80f64f90[lbl_80f64ff4] = val;
    lbl_80f64ff4++;
    if (lbl_80f64ff4 >= 25)
    {
        lbl_80f64ff4 = 0;
    }

    s32 idx = (s32)lbl_80f64ff4 - 1;
    if (idx < 0)
    {
        idx = 24;
    }

    s32 i;
    u32 match = 0;
    for (i = 24; i >= 0; i--)
    {
        if (lbl_80f64f90[idx] == lbl_80daac18[i])
        {
            match++;
        }
        idx--;
        if (idx < 0)
        {
            idx = 24;
        }
    }

    if (match == 25)
    {
        evtSetValue(entry, args[1], 1);
    }
    else
    {
        evtSetValue(entry, args[1], 0);
    }
    return EVT_RET_CONTINUE;
}

s32 func_80c5d004(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name1 = (const char *)evtGetValue(entry, args[0]);
    const char * name2 = (const char *)evtGetValue(entry, args[1]);
    f32 dx = evtGetFloat(entry, args[2]);
    evtGetFloat(entry, args[3]);
    f32 dz = evtGetFloat(entry, args[4]);

    u8 * p = (u8 *)func_80130e80(0);
    if (p == NULL)
    {
        return EVT_RET_CONTINUE;
    }
    if (*(void **)(p + 0x30) == NULL)
    {
        return EVT_RET_CONTINUE;
    }
    if (strcmp(name1, hitGetName(*(HitObj **)(p + 0x30))) != 0 &&
        strcmp(name2, hitGetName(*(HitObj **)(p + 0x30))) != 0)
    {
        return EVT_RET_CONTINUE;
    }

    *(f32 *)(p + 0x34) += dx;
    *(f32 *)(p + 0x3c) += dz;
    return EVT_RET_CONTINUE;
}

}
