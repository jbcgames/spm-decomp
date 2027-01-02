#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/memory.h>
#include <msl/string.h>

extern "C" {

extern void * camGetPtr(s32 id);
extern void * marioGetPtr(void);
extern void * npcGetWorkPtr(void);
extern void npcSetAnim(void * npc, s32 anim, s32 unk);

extern u8 lbl_80439b70[];
extern void func_801d0640(void * list, s32 maxCount, s32 mode, Vec3 minPos, Vec3 maxPos, s32 unk1, s32 unk2);
extern void func_801c7f68(s32 unk0, void * npc, s32 unk2, s32 unk3, s32 unk4, s32 unk5);
extern void func_801aaca4(void * npc);
extern void func_801ca1a4(void * npc, void * pos);
extern void func_801c018c(void * npc, s32 anim, s32 unk);
extern void func_800b6948(void);
extern void * func_8009738c(s32 unk, f32 x, f32 y, f32 z, f32 scale);
extern void func_800974f0(void * p, s32 unk1, s32 unk2);
extern void func_800974fc(void * p);

s32 func_80c54284(EvtEntry * entry, bool isFirstCall);
s32 func_80c5450c(EvtEntry * entry, bool isFirstCall);
s32 func_80c54758(EvtEntry * entry, bool isFirstCall);
s32 func_80c5477c(EvtEntry * entry, bool isFirstCall);
s32 func_80c54818(EvtEntry * entry, bool isFirstCall);

s32 func_80c54284(EvtEntry * entry, bool isFirstCall)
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
        minPos.x = 2700.0f;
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

    minPos.x -= 300.0f;
    maxPos.x += 300.0f;
    minPos.y -= 300.0f;
    maxPos.y += 300.0f;
    func_801d0640(list, 0x50, 0, minPos, maxPos, 0, 0x1e);

    s32 i;
    for (i = 0; i < 0x50; i++)
    {
        if (list[i] != NULL)
        {
            u8 * npc = *(u8 **)(list[i] + 0x388);
            *(u32 *)(npc + 8) |= 0x80;
            *(void **)(list[i] + 0x4c) = lbl_80439b70;
            *(u32 *)(*(u8 **)(list[i] + 0x388) + 0x574) = 0;
            func_801c7f68(0, *(u8 **)(list[i] + 0x388), 0x11, 0x63, 0, 0);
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

s32 func_80c5450c(EvtEntry * entry, bool isFirstCall)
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
        if (minPos.x < 3200.0f)
        {
            f32 dx = maxPos.x - minPos.x;
            minPos.x = 3200.0f;
            maxPos.x = 3200.0f + dx;
        }
        else
        {
            minPos.x -= 300.0f;
            maxPos.x += 300.0f;
        }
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

    minPos.y -= 300.0f;
    maxPos.y += 300.0f;
    func_801d0640(list, 0x50, 0, minPos, maxPos, 0, 0x1e);

    s32 i;
    for (i = 0; i < 0x50; i++)
    {
        if (list[i] != NULL)
        {
            u8 * npc = *(u8 **)(list[i] + 0x388);
            u8 * child = *(u8 **)(npc + 0x714);
            if (!(*(u32 *)(npc + 8) & 0x44000) && !(*(u32 *)(list[i] + 0x30) & 0x100))
            {
                evtDeleteID(*(s32 *)(npc + 0x394));
                *(s32 *)(npc + 0x394) = 0;
                *(u32 *)(npc + 0x398) &= ~1;
                func_801ca1a4(npc, npc + 0x44);
                npcSetAnim(npc, 4, 0);
                while (child != NULL)
                {
                    func_801c018c(child, 4, 0);
                    child = *(u8 **)(child + 0x390);
                }
            }
        }
    }

    __memFree(1, list);
    return EVT_RET_CONTINUE;
}

s32 func_80c54758(EvtEntry * entry, bool isFirstCall)
{
    (void)entry;
    (void)isFirstCall;
    func_800b6948();
    return EVT_RET_CONTINUE;
}

s32 func_80c5477c(EvtEntry * entry, bool isFirstCall)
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

s32 func_80c54818(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    if (evtGetValue(entry, GSW(0)) < 0x68)
    {
        return EVT_RET_CONTINUE;
    }
    u8 * work = (u8 *)npcGetWorkPtr();
    u8 * npc = *(u8 **)(work + 8);
    for (s32 i = 0; i < *(s32 *)(work + 4); i++, npc += 0x748)
    {
        if ((*(u32 *)(npc + 8) & 1) && *(f32 *)(npc + 0x2a0) >= 3200.0f)
        {
            func_801aaca4(npc);
        }
    }
    return EVT_RET_CONTINUE;
}

}
