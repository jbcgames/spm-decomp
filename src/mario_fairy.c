#include <common.h>
#include <spm/camdrv.h>
#include <spm/fairy.h>
#include <spm/mario.h>
#include <spm/mario_fairy.h>
#include <spm/mario_pouch.h>
#include <spm/memory.h>
#include <spm/seqdrv.h>
#include <spm/system.h>

extern "C" {

bool func_8015161c(void);
bool func_801521e4(void);

void func_8016d898(void);
void func_801671a8(void);
void func_8016202c(void);
void func_801764a4(void);
void func_801706dc(void);
void func_8016c774(void);
void func_80165240(void);
void func_8016d8f0(void);
void func_8016e4ac(void);
void func_8016a448(void);
void func_8016bb24(void);
void func_8016c0ac(void);

static FairyUseFuncDef lbl_80426b30[13] = {
    { 0xdc, (void *)func_8016d898 },
    { 0xdd, (void *)func_801671a8 },
    { 0xde, (void *)func_8016202c },
    { 0xdf, (void *)func_801764a4 },
    { 0xe0, (void *)func_801706dc },
    { 0xe1, (void *)func_8016c774 },
    { 0xe2, (void *)func_80165240 },
    { 0xe5, (void *)func_8016d8f0 },
    { 0xe3, (void *)func_8016e4ac },
    { 0xe4, (void *)func_8016a448 },
    { 0xe6, (void *)func_8016bb24 },
    { 0xe7, (void *)func_8016c0ac },
    { 0x0, NULL },
};
typedef s32 (*FairyUseFunc)(s32, s32);

#define MARIO_FAIRY_MAX 10
#define ITEM_ID_FAIRY_START 0xdc
#define ITEM_ID_FAIRY_MAX 0xe8

STRIPPED(void marioFairyCancelId(s32 id))
void marioFairyCancelId(s32 id)
{
    SPM_ASSERT_(0, (id >= 0 || id < MARIO_FAIRY_MAX), "marioFairyCancelId(): 変なID[%d]", id);
}

void func_80130a50(void);
void func_80130ac0(void);
void func_80130b30(void);
void func_80130c80(s32 level);
void func_80130d64(s32 id, void * param);
bool func_80130e50(void * data, bool deletionHint);
bool func_80130e58(void * data, s32 level);
bool func_80130e78(void * data, s32 command);
void * func_80130e80(s32 id);
s32 func_80130ed8(s32 id);
s32 func_80130f2c(u16 flags, u8 id, void * data, MarioFairyFlagDeleteFunc * flagDeleteFunc,
                  MarioFairyDeleteFunc * deleteFunc, MarioFairyMainFunc * mainFunc);
s32 func_80131054(s32 id);
s32 func_801310c4(void);
void * func_80131124(s32 id);
s32 func_801311bc(void);

static MarioFairy * lbl_805ae8f8;
static s32 lbl_805ae8fc;

void func_80130a50(void)
{
    MarioWork * mp = marioGetPtr();
    for (s32 i = 0; i < 10; i++)
    {
        mp->fairy[i].slotId = (u8)i;
    }
}

void func_80130ac0(void)
{
    MarioWork * mp = marioGetPtr();
    for (s32 i = 0; i < 10; i++)
    {
        mp->fairy[i].slotId = (u8)i;
    }
}

void func_80130b30(void)
{
    MarioWork * mp = marioGetPtr();
    MarioFairy * fairy = mp->firstFairy;
    MarioFairy * prev = NULL;

    if (seqGetSeq() != SEQ_GAME)
    {
        return;
    }

    while (fairy != NULL)
    {
        bool deletionHint;
        if (fairy->flags & 0x8000)
        {
            fairy->flags &= ~0x8000;
            deletionHint = true;
        }
        else
        {
            deletionHint = false;
        }

        if (fairy->flagDeleteFunc(fairy->data, deletionHint))
        {
            if (fairy->data != NULL)
            {
                if (fairy->flags & 0x2)
                {
                    __memFree(HEAP_MAIN, fairy->data);
                }
                else
                {
                    __memFree(HEAP_MAP, fairy->data);
                }
                fairy->data = NULL;
            }
            fairy->flags &= ~0x1;

            if (fairy == mp->lastFairy)
            {
                mp->lastFairy = prev;
            }
            if (prev != NULL)
            {
                prev->prev = fairy->prev;
                fairy->next = prev;
            }
            else
            {
                mp->firstFairy = fairy->prev;
                fairy->next = NULL;
            }
            fairy = fairy->prev;
        }
        else
        {
            prev = fairy;
            fairy = fairy->prev;
        }
    }

    for (fairy = marioGetPtr()->firstFairy; fairy != NULL; fairy = fairy->prev)
    {
        fairy->mainFunc(fairy->data, 5);
    }
}

void func_80130c80(s32 level)
{
    MarioWork * mp = marioGetPtr();
    MarioFairy * fairy = mp->firstFairy;
    MarioFairy * prev = NULL;

    while (fairy != NULL)
    {
        if (((bool (*)(void *, void *))fairy->deleteFunc)(fairy->data, (void *)level))
        {
            if (fairy->data != NULL)
            {
                if (fairy->flags & 0x2)
                {
                    __memFree(HEAP_MAIN, fairy->data);
                }
                else
                {
                    __memFree(HEAP_MAP, fairy->data);
                }
                fairy->data = NULL;
            }
            fairy->flags &= ~0x1;

            if (fairy == mp->lastFairy)
            {
                mp->lastFairy = prev;
            }
            if (prev != NULL)
            {
                prev->prev = fairy->prev;
                fairy->next = prev;
            }
            else
            {
                mp->firstFairy = fairy->prev;
                fairy->next = NULL;
            }
            fairy = fairy->prev;
        }
        else
        {
            prev = fairy;
            fairy = fairy->prev;
        }
    }
}

void func_80130d64(s32 id, void * param)
{
    MarioWork * mp = marioGetPtr();
    MarioFairy * fairy = mp->firstFairy;
    MarioFairy * prev = NULL;

    while (fairy != NULL)
    {
        if (fairy->id == id)
        {
            fairy->deleteFunc(fairy->data, param);
            if (fairy->data != NULL)
            {
                if (fairy->flags & 0x2)
                {
                    __memFree(HEAP_MAIN, fairy->data);
                }
                else
                {
                    __memFree(HEAP_MAP, fairy->data);
                }
                fairy->data = NULL;
            }
            fairy->flags &= ~0x1;

            if (fairy == mp->lastFairy)
            {
                mp->lastFairy = prev;
            }
            if (prev != NULL)
            {
                prev->prev = fairy->prev;
                fairy->next = prev;
            }
            else
            {
                mp->firstFairy = fairy->prev;
                fairy->next = NULL;
            }
            fairy = fairy->prev;
        }
        else
        {
            prev = fairy;
            fairy = fairy->prev;
        }
    }
}

bool func_80130e50(void * data, bool deletionHint)
{
    (void)data;
    (void)deletionHint;
    return false;
}

bool func_80130e58(void * data, s32 level)
{
    (void)data;
    if (level == 11)
    {
        return true;
    }
    return level == 3;
}

bool func_80130e78(void * data, s32 command)
{
    (void)data;
    (void)command;
    return false;
}

void * func_80130e80(s32 id)
{
    for (MarioFairy * fairy = marioGetPtr()->firstFairy; fairy != NULL; fairy = fairy->prev)
    {
        if (fairy->id == id)
        {
            return fairy->data;
        }
    }
    return NULL;
}

s32 func_80130ed8(s32 id)
{
    MarioFairy * fairy = marioGetPtr()->firstFairy;
    s32 count = 0;
    while (fairy != NULL)
    {
        if (fairy->id == id)
        {
            count++;
        }
        fairy = fairy->prev;
    }
    return count;
}

s32 func_80130f2c(u16 flags, u8 id, void * data, MarioFairyFlagDeleteFunc * flagDeleteFunc,
                  MarioFairyDeleteFunc * deleteFunc, MarioFairyMainFunc * mainFunc)
{
    MarioWork * mp = marioGetPtr();
    MarioFairy * fairy = mp->fairy;

    for (s32 i = 0; i < 10; i++, fairy++)
    {
        if (!(fairy->flags & 0x1))
        {
            fairy->flags = (u16)(flags | 0x8001);
            fairy->id = id;
            fairy->data = data;

            if (flagDeleteFunc != NULL)
            {
                fairy->flagDeleteFunc = flagDeleteFunc;
            }
            else
            {
                fairy->flagDeleteFunc = func_80130e50;
            }

            if (deleteFunc != NULL)
            {
                fairy->deleteFunc = deleteFunc;
            }
            else
            {
                fairy->deleteFunc = (MarioFairyDeleteFunc *)func_80130e58;
            }

            if (mainFunc != NULL)
            {
                fairy->mainFunc = mainFunc;
            }
            else
            {
                fairy->mainFunc = (MarioFairyMainFunc *)func_80130e78;
            }

            if (mp->lastFairy != NULL)
            {
                mp->lastFairy->prev = fairy;
                fairy->next = mp->lastFairy;
            }
            else
            {
                mp->firstFairy = fairy;
                fairy->next = NULL;
            }
            mp->lastFairy = fairy;
            fairy->prev = NULL;
            return i;
        }
    }

    SPM_ASSERT_(410, 0, "mp->fairy[] の空きがありません");
    return -1;
}

s32 func_80131054(s32 id)
{
    MarioFairy * fairy = marioGetPtr()->firstFairy;
    lbl_805ae8f8 = fairy;
    lbl_805ae8fc = id;

    while (fairy != NULL)
    {
        if (fairy->id == id)
        {
            lbl_805ae8f8 = fairy->prev;
            return fairy->slotId;
        }
        fairy = fairy->prev;
    }

    lbl_805ae8f8 = NULL;
    return -1;
}

s32 func_801310c4(void)
{
    marioGetPtr();
    for (MarioFairy * fairy = lbl_805ae8f8; fairy != NULL; fairy = fairy->prev)
    {
        if (fairy->id == lbl_805ae8fc)
        {
            lbl_805ae8f8 = fairy->prev;
            return fairy->slotId;
        }
    }
    lbl_805ae8f8 = NULL;
    return -1;
}

void * func_80131124(s32 id)
{
    MarioWork * mp = marioGetPtr();
    SPM_ASSERT_(468, (id >= 0 && id < MARIO_FAIRY_MAX), "marioFairyIdToData(): 無効なID[%d]", id);
    if (!(mp->fairy[id].flags & 0x1))
    {
        return NULL;
    }
    return mp->fairy[id].data;
}

STRIPPED(void marioFairyChgKind(s32 id))
void marioFairyChgKind(s32 id)
{
    SPM_ASSERT_(0, (id >= 0 && id < MARIO_FAIRY_MAX), "marioFairyChgKind(): 無効なID[%d]", id);
}

static FairyUseFunc getFairyUseFunc(s32 itemId)
{
    FairyUseFuncDef * def = lbl_80426b30;
    SPM_ASSERT_(519, itemId >= ITEM_ID_FAIRY_START && itemId < ITEM_ID_FAIRY_MAX, "妖精のアイテムIDが不正です(%d)", itemId);
    while (def->itemId != 0)
    {
        if ((s32)def->itemId == itemId)
        {
            return (FairyUseFunc)def->useFunc;
        }
        def++;
    }
    return NULL;
}

static FairyUseFunc findUseFunc(s32 itemId)
{
    for (FairyUseFuncDef * def = lbl_80426b30; def->itemId != 0; def++)
    {
        if ((s32)def->itemId == itemId)
        {
            return (FairyUseFunc)def->useFunc;
        }
    }
    return NULL;
}

s32 func_801311bc(void)
{
    MarioWork * mp = marioGetPtr();
    *(u32 *)&mp->unknown_0xe78[0] = 0;
    *(u32 *)&mp->unknown_0xe78[4] = 0;

    if (!marioChkKey() || !marioCtrlOnChk() || (mp->flags & 0x10))
    {
        return 0;
    }

    if (mp->flags & 0x4000)
    {
        return 0;
    }

    if (mp->miscFlags & 0x10002)
    {
        return 0;
    }

    if (mp->flags & 0x40000000)
    {
        return 0;
    }

    if (mp->miscFlags & 0x800000)
    {
        return 0;
    }

    if (mp->motionId >= 0x23 && mp->motionId <= 0x43)
    {
        return 0;
    }

    s32 itemId = ((s32 (*)(void))pouchGetCurPixl)();
    if (camUnusedCheck())
    {
        itemId = 0;
    }

    s32 param1;
    s32 param2;
    FairyUseFunc useFunc = NULL;

    if (func_8015161c())
    {
        if (itemId != 0)
        {
            useFunc = getFairyUseFunc(itemId);
            param1 = itemId;
            param2 = 0x400;
        }
    }
    else if (func_801521e4())
    {
        useFunc = findUseFunc(0xdc);
        param1 = 0;
        param2 = 0x10;
    }
    else if (mp->trigFlags & 0x400000)
    {
        useFunc = getFairyUseFunc(*(s32 *)&mp->unknown_0x1388[0x147c - 0x1388]);
        param1 = *(s32 *)&mp->unknown_0x1388[0x147c - 0x1388];
        param2 = 0x100;
        mp->trigFlags &= ~0x400000;
        *(u32 *)&mp->unknown_0x1388[0x147c - 0x1388] = 0;
    }

    if (useFunc == NULL)
    {
        return 0;
    }

    if (param2 == 0x400)
    {
        FairyEntry * fairy = fairyIdToPtr(0);
        if (fairy == NULL)
        {
            return 0;
        }
        if (fairy->runMode != 2)
        {
            return 0;
        }
    }

    if (mp->caught.npc != NULL && param1 != 0xdd)
    {
        return 0;
    }

    return useFunc(param1, param2);
}

}
