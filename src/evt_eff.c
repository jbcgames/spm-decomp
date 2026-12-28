#include <common.h>
#define func_80061c28 _hdr_func_80061c28
#include <spm/effdrv.h>
#undef func_80061c28
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/npcdrv.h>
#include <msl/math.h>
#include <msl/string.h>

extern "C" {

s16 * func_80061c28(const char * effType);
void __assert2(const char * file, s32 line, const char * cond, const char * msg, ...);
void * guideGetWork(void);
f32 func_80121948(void);
f32 func_801318f8(void);
NPCEntry * evtNpcNameToPtr(EvtEntry * entry, const char * name);

EffEntry * func_800c7944(s32 p1, f32 f1, f32 f2, f32 f3, f32 f4);
EffEntry * func_800c2990(s32 p1, s32 p2, f32 f1, f32 f2, f32 f3, f32 f4);
EffEntry * effSmallStar(s32 p1, s32 p2, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6);
EffEntry * func_800ca6f8(s32 p1, f32 f1, f32 f2, f32 f3, f32 f4);
EffEntry * func_800ccc6c(s32 p1, f32 f1, f32 f2, f32 f3);
EffEntry * func_800cd558(s32 p1, s32 p2, s32 p3, f32 f1, f32 f2, f32 f3);
EffEntry * func_800c63a0(s32 p1, s32 p2, f32 f1, f32 f2, f32 f3, f32 f4);
EffEntry * func_800cc01c(s32 p1, f32 f1, f32 f2, f32 f3, f32 f4);
EffEntry * func_80094e44(s32 p1, f32 f1, f32 f2, f32 f3);
EffEntry * func_8009461c(s32 p1, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6);
EffEntry * func_80091654(s32 p1, f32 f1, f32 f2, f32 f3);
EffEntry * func_80093520(s32 p1, f32 f1, f32 f2, f32 f3, f32 f4);
EffEntry * func_800939e0(s32 p1, f32 f1, f32 f2, f32 f3, f32 f4);
EffEntry * func_800979a4(s32 p1, f32 f1, f32 f2, f32 f3);
EffEntry * func_80096d70(s32 p1, f32 f1, f32 f2, f32 f3);
EffEntry * func_800a0210(s32 p1, f32 f1, f32 f2, f32 f3);
EffEntry * func_800930d4(s32 p1, f32 f1, f32 f2, f32 f3, f32 f4);
EffEntry * func_800b4a04(f32 f1, f32 f2, f32 f3, f32 f4, f32 f5);
EffEntry * func_8009a084(s32 p1, f32 f1, f32 f2, f32 f3);
EffEntry * func_800a04ec(s32 p1, f32 f1, f32 f2, f32 f3);
EffEntry * func_8009cfe0(s32 p1, f32 f1, f32 f2, f32 f3);
EffEntry * func_8009d498(s32 p1, f32 f1, f32 f2, f32 f3);
EffEntry * func_8009f888(f32 f1, f32 f2, f32 f3, f32 f4);
EffEntry * func_800987a4(s32 p1, f32 f1, f32 f2, f32 f3, f32 f4);
EffEntry * func_800aa838(s32 p1, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7);
EffEntry * func_800a98bc(s32 p1, f32 f1, f32 f2, f32 f3, f32 f4);
EffEntry * func_800a1260(s32 p1, s32 p2, s32 p3, s32 p4, f32 f1, f32 f2, f32 f3, f32 f4);
EffEntry * func_80094020(s32 p1, s32 p2, f32 f1, f32 f2, f32 f3);
EffEntry * func_800b406c(s32 p1, f32 f1, f32 f2, f32 f3);
EffEntry * effSpmConfetti(s32 p1, s32 p2, f32 f1, f32 f2, f32 f3);
EffEntry * func_800b5938(s32 p1, f32 f1, f32 f2, f32 f3, f32 f4);
EffEntry * func_800b7678(s32 p1, f32 f1, f32 f2, f32 f3);
EffEntry * func_800a4fb4(s32 p1, s32 p2, f32 f1, f32 f2, f32 f3, f32 f4);
EffEntry * func_800ba858(s32 p1, f32 f1, f32 f2, f32 f3, f32 f4);
void func_800ba9d0(EffEntry * eff);
void func_800baab8(EffEntry * eff, s32 p2, void * p3);
EffEntry * func_800bb3f0(s32 p1, f32 f1, f32 f2, f32 f3, f32 f4);
void func_800bb5f8(EffEntry * eff, s32 p2, void * p3);
EffEntry * func_800bbfa4(s32 p1, f32 f1, f32 f2, f32 f3, f32 f4);
EffEntry * func_800bd378(s32 p1, f32 f1, f32 f2, f32 f3);
EffEntry * func_80099600(f32 f1, f32 f2, f32 f3);
EffEntry * func_80252870(s32 p1, f32 f1, f32 f2, f32 f3);
EffEntry * func_80250b18(s32 p1, f32 f1, f32 f2, f32 f3);
EffEntry * func_800d17c8(s32 p1, s32 p2, s32 p3, f32 f1, f32 f2, f32 f3);
EffEntry * func_800ab688(s32 p1, f32 f1, f32 f2, f32 f3, f32 f4);
EffEntry * func_800a95fc(s32 p1, f32 f1, f32 f2, f32 f3, f32 f4);
EffEntry * func_800c9f60(s32 p1, s32 p2, s32 p3, f32 f1, f32 f2, f32 f3);
EffEntry * func_8024f138(s32 p1, f32 f1, f32 f2, f32 f3);
EffEntry * func_802542a0(s32 p1, f32 f1, f32 f2, f32 f3);
EffEntry * func_802540cc(s32 p1, f32 f1, f32 f2, f32 f3);
EffEntry * func_800c3c30(s32 p1, s32 p2, s32 p3, s32 p4, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5);

s32 evt_eff(EvtEntry * entry, bool isFirstCall);
s32 evt_eff_softdelete(EvtEntry * entry, bool isFirstCall);
s32 func_800e617c(EvtEntry * entry, bool isFirstCall);
s32 func_800e61b0(EvtEntry * entry, bool isFirstCall);
s32 func_800e61e0(EvtEntry * entry, bool isFirstCall);
s32 func_800e6210(EvtEntry * entry, bool isFirstCall);
s32 func_800e6250(EvtEntry * entry, bool isFirstCall);

static inline s32 getValAt(EvtEntry * entry, EvtVar * a, s32 i)
{
    return evtGetValue(entry, a[i]);
}
static inline f32 getFltAt(EvtEntry * entry, EvtVar * a, s32 i)
{
    return evtGetFloat(entry, a[i]);
}

s32 evt_eff(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, *args);
    evtGetValue(entry, *args);
    evtGetValue(entry, *args++);
    const char * effType = (const char *) evtGetValue(entry, *args);
    evtGetValue(entry, *args);
    evtGetValue(entry, *args++);
    EvtVar * fargs = args;
    EvtVar * iargs = args;

    s32 i0 = evtGetValue(entry, *iargs++);
    evtGetValue(entry, *iargs++);
    evtGetValue(entry, *iargs++);
    evtGetValue(entry, *iargs++);
    s32 i4 = evtGetValue(entry, *iargs++);
    s32 i5 = evtGetValue(entry, *iargs++);
    s32 i6 = evtGetValue(entry, *iargs++);
    s32 i7 = evtGetValue(entry, *iargs++);
    s32 i8 = evtGetValue(entry, *iargs++);
    evtGetValue(entry, *iargs++);
    evtGetValue(entry, *iargs++);
    evtGetValue(entry, *iargs++);
    evtGetValue(entry, *iargs++);

    f32 f0 = evtGetFloat(entry, *fargs++);
    f32 f1 = evtGetFloat(entry, *fargs++);
    f32 f2 = evtGetFloat(entry, *fargs++);
    f32 f3 = evtGetFloat(entry, *fargs++);
    f32 f4 = evtGetFloat(entry, *fargs++);
    f32 f5 = evtGetFloat(entry, *fargs++);
    f32 f6 = evtGetFloat(entry, *fargs++);
    f32 f7 = evtGetFloat(entry, *fargs++);
    evtGetFloat(entry, *fargs++);
    evtGetFloat(entry, *fargs++);
    evtGetFloat(entry, *fargs++);
    evtGetFloat(entry, *fargs++);
    evtGetFloat(entry, *fargs++);

    EffEntry * eff = NULL;
    s16 effId = *func_80061c28(effType);

    switch (effId)
    {
        case 0:
            eff = func_800c7944(i0, f1, f2, f3, f4);
            break;
        case 2:
            eff = func_800c2990(i0, i6, f1, f2, f3, f4);
            break;
        case 1:
            eff = effSmallStar(i0, i8, f1, f2, f3, f4, f5, f6);
            break;
        case 4:
            eff = func_800ca6f8(i0, f1, f2, f3, f4);
            break;
        case 6:
            eff = func_800ccc6c(i0, f1, f2, f3);
            break;
        case 10:
            eff = func_800cd558(i0, i5, i6, f1, f2, f3);
            break;
        case 14:
            eff = func_800c63a0(i0, i6, f1, f2, f3, f4);
            break;
        case 15:
            eff = func_800cc01c(i0, f1, f2, f3, f4);
            break;
        case 27:
            eff = func_80094e44(i0, f1, f2, f3);
            break;
        case 26:
            eff = func_8009461c(i0, f1, f2, f3, f4, f5, f6);
            break;
        case 22:
            eff = func_80091654(i4, f0, f1, f2);
            break;
        case 24:
            eff = func_80093520(i0, f1, f2, f3, f4);
            break;
        case 25:
            eff = func_800939e0(i0, f1, f2, f3, f4);
            break;
        case 33:
            eff = func_800979a4(i0, f1, f2, f3);
            break;
        case 29:
            eff = func_80096d70(i0, f1, f2, f3);
            break;
        case 52:
            eff = func_800a0210(i0, f1, f2, f3);
            break;
        case 21:
            eff = func_800930d4(i0, f1, f2, f3, f4);
            break;
        case 30:
            eff = func_800b4a04((f32) i0, f1, f2, f3, f4);
            break;
        case 41:
            eff = func_8009a084(i0, f1, f2, f3);
            break;
        case 53:
            eff = func_800a04ec(i0, f1, f2, f3);
            break;
        case 44:
            eff = func_8009cfe0(i0, f1, f2, f3);
            break;
        case 45:
            eff = func_8009d498(i0, f1, f2, f3);
            break;
        case 39:
            eff = func_8009f888(f0, f1, f2, f3);
            break;
        case 34:
            eff = func_800987a4(i0, f1, f2, f3, f4);
            break;
        case 77:
            eff = func_800aa838(i0, f1, f2, f3, f4, f5, f6, f7);
            break;
        case 74:
            eff = func_800a98bc(i0, f1, f2, f3, f4);
            break;
        case 56:
            eff = func_800a1260(i0, i6, i7, 0, f1, f2, f3, f4);
            break;
        case 23:
            eff = func_80094020(i0, 0, f1, f2, f3);
            break;
        case 98:
            eff = func_800b406c(i0, f1, f2, f3);
            break;
        case 99:
            eff = effSpmConfetti(i0, i5, f1, f2, f3);
            break;
        case 100:
            eff = func_800b5938(i0, f1, f2, f3, f4);
            break;
        case 102:
            eff = func_800b7678(i0, f1, f2, f3);
            break;
        case 61:
            eff = func_800a4fb4(i0, i6, f1, f2, f3, f4);
            break;
        case 108:
            eff = func_800ba858(i0, f1, f2, f3, f4);
            if (strcmp((const char *) i6, "target") == 0 ||
                strcmp((const char *) i6, "mario") == 0)
            {
                func_800ba9d0(eff);
            }
            else
            {
                func_800baab8(eff, entry->id, evtNpcNameToPtr(entry, (const char *) i6)->name);
            }
            break;
        case 109:
            eff = func_800bb3f0(i0, f1, f2, f3, f4);
            if (strcmp((const char *) i6, "target") == 0 ||
                strcmp((const char *) i6, "mario") == 0)
            {
                func_800ba9d0(eff);
            }
            else
            {
                func_800bb5f8(eff, entry->id, evtNpcNameToPtr(entry, (const char *) i6)->name);
            }
            break;
        case 110:
            eff = func_800bbfa4(i0, f1, f2, f3, f4);
            break;
        case 113:
            eff = func_800bd378(i0, f1, f2, f3);
            break;
        case 36:
            eff = func_80099600(f0, f1, f2);
            break;
        case 154:
            eff = func_80252870(i0, f1, f2, f3);
            break;
        case 145:
            eff = func_80250b18(i0, f1, f2, f3);
            break;
        case 20:
            eff = func_800d17c8(i0, i5, (s32) f5, f1, f2, f3);
            break;
        case 80:
            eff = func_800ab688(i0, f1, f2, f3, f4);
            break;
        case 73:
            eff = func_800a95fc(i0, f1, f2, f3, f4);
            break;
        case 9:
            eff = func_800c9f60(i4, i5, i6, f0, f1, f2);
            break;
        case 135:
            eff = func_8024f138(i0, f1, f2, f3);
            break;
        case 160:
            eff = func_802542a0(i0, f1, f2, f3);
            break;
        case 161:
            eff = func_802540cc(i0, f1, f2, f3);
            break;
    }

    if (eff != NULL && name != NULL && strcmp(name, "") != 0)
    {
        effSetName(eff, name);
    }

    return EVT_RET_CONTINUE;
}

s32 evt_eff_softdelete(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    effSoftDelete(effNameToPtr((const char *) evtGetValue(entry, args[0])));
    return EVT_RET_CONTINUE;
}

s32 func_800e617c(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    effDelete(effNameToPtr((const char *) evtGetValue(entry, args[0])));
    return EVT_RET_CONTINUE;
}

s32 func_800e61b0(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    effSoftDelete((EffEntry *) evtGetValue(entry, args[0]));
    return EVT_RET_CONTINUE;
}

s32 func_800e61e0(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    effDelete((EffEntry *) evtGetValue(entry, args[0]));
    return EVT_RET_CONTINUE;
}

s32 func_800e6210(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    return effNameToPtr((const char *) evtGetValue(entry, args[0])) != NULL ? EVT_RET_BLOCK_WEAK
                                                                            : EVT_RET_CONTINUE;
}

void _evt_eff_rodata_dummy(void);
void _evt_eff_rodata_dummy(void)
{
    __assert2("evt_eff.c", 0, "0", "\x82\xa8\x82\xa9\x82\xb5\x82\xa2");
}

s32 func_800e6250(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 type = evtGetValue(entry, args[0]);
    const char * name = (const char *) evtGetValue(entry, args[1]);
    const char * target = (const char *) evtGetValue(entry, args[2]);
    s32 i3 = evtGetValue(entry, args[3]);
    s32 i4 = evtGetValue(entry, args[4]);
    f32 f5 = evtGetFloat(entry, args[5]);
    f32 f6 = evtGetFloat(entry, args[6]);
    f32 f7 = evtGetFloat(entry, args[7]);
    f32 f8 = evtGetFloat(entry, args[8]);
    f32 f9 = evtGetFloat(entry, args[9]);
    s32 i10 = evtGetValue(entry, args[10]);

    EffEntry * eff = NULL;

    switch (type)
    {
        case 0:
        {
            MarioWork * mario = marioGetPtr();
            f5 = 0.0f;
            f6 = (2.0f * func_801318f8()) / 15.0f;
            f7 = 0.0f;
            f8 = func_801318f8() / 15.0f;
            if (mario->character == 2)
            {
                f32 speed = 3.0f;
                f5 += speed * -cosf(0.01745329238474369f * mario->dispDirectionCurrent);
                f7 += speed * sinf(0.01745329238474369f * mario->dispDirectionCurrent);
            }
            eff = func_800c3c30(i3, i4, -1, i10, f5, f6, f7, f8, f9);
            break;
        }
        case 1:
        {
            NPCEntry * npc;
            if (strcmp(target, "me") == 0)
            {
                npc = (NPCEntry *) entry->ownerNPC;
            }
            else
            {
                npc = npcNameToPtr(target);
            }
            f5 = 0.0f;
            f6 = (2.0f * *(f32 *) ((u8 *) npc + 0x39c)) / 15.0f;
            f7 = 0.0f;
            f8 = *(f32 *) ((u8 *) npc + 0x39c) / 15.0f;
            eff = func_800c3c30(i3, i4, (s32) npc, i10, f5, f6, f7, f8, f9);
            break;
        }
        case 2:
            eff = func_800c3c30(i3, i4, 0, i10, f5, f6, f7, f8, f9);
            break;
        case 3:
        {
            guideGetWork();
            f5 = 0.0f;
            f6 = (2.0f * func_80121948()) / 15.0f;
            f7 = 0.0f;
            f8 = func_80121948() / 15.0f;
            eff = func_800c3c30(i3, i4, -2, i10, f5, f6, f7, f8, f9);
            break;
        }
    }

    if (name != NULL && strcmp(name, "") != 0 && eff != NULL)
    {
        effSetName(eff, name);
    }

    return EVT_RET_CONTINUE;
}

}
