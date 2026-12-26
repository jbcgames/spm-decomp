#include <common.h>
#include <msl/math.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/icondrv.h>
#define func_8007bc2c _hdr_func_8007bc2c
#include <spm/itemdrv.h>
#undef func_8007bc2c
#include <spm/mario.h>
#include <spm/system.h>

extern "C" {

s32 func_8007bc2c(const char * name);

s32 evt_item_entry(EvtEntry * entry, bool isFirstCall);
s32 func_800ecd70(EvtEntry * entry, bool isFirstCall);
s32 evt_item_set_position(EvtEntry * entry, bool isFirstCall);
s32 evt_item_get_position(EvtEntry * entry, bool isFirstCall);
s32 evt_item_flag_onoff(EvtEntry * entry, bool isFirstCall);
s32 func_800ecf80(EvtEntry * entry, bool isFirstCall);
s32 func_800ed020(EvtEntry * entry, bool isFirstCall);
s32 func_800ed0bc(EvtEntry * entry, bool isFirstCall);
s32 evt_item_wait_collected(EvtEntry * entry, bool isFirstCall);
s32 func_800ed188(EvtEntry * entry, bool isFirstCall);
s32 func_800ed1dc(EvtEntry * entry, bool isFirstCall);
s32 func_800ed468(EvtEntry * entry, bool isFirstCall);
s32 func_800ed66c(EvtEntry * entry, bool isFirstCall);

s32 evt_item_entry(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, *args++);
    s32 type = evtGetValue(entry, *args++);
    evtGetValue(entry, *args++);
    f32 x = evtGetFloat(entry, *args++);
    f32 y = evtGetFloat(entry, *args++);
    f32 z = evtGetFloat(entry, *args++);
    s32 behaviour = evtGetValue(entry, *args++);
    EvtScriptCode * script = (EvtScriptCode *) *args++;
    s32 var = *args++;
    EvtVar outVar = *args;
    ItemEntry * item = itemEntry(name, type, behaviour, x, y, z, script, var);
    if (outVar != 0)
    {
        evtSetValue(entry, *args, (s32) item);
    }

    return EVT_RET_CONTINUE;
}

s32 func_800ecd70(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    itemDelete((const char *) evtGetValue(entry, args[0]));
    return EVT_RET_CONTINUE;
}

s32 evt_item_set_position(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    f32 x = evtGetFloat(entry, args[1]);
    f32 y = evtGetFloat(entry, args[2]);
    f32 z = evtGetFloat(entry, args[3]);

    ItemEntry * item = itemNameToPtr(name);
    if (item != NULL)
    {
        item->position.x = x;
        item->position.y = y;
        item->position.z = z;
    }

    return EVT_RET_CONTINUE;
}

s32 evt_item_get_position(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);

    ItemEntry * item = itemNameToPtr(name);
    if (item != NULL)
    {
        evtSetFloat(entry, args[1], item->position.x);
        evtSetFloat(entry, args[2], item->position.y);
        evtSetFloat(entry, args[3], item->position.z);
    }

    return EVT_RET_CONTINUE;
}

s32 evt_item_flag_onoff(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 on = evtGetValue(entry, args[0]);
    const char * name = (const char *) evtGetValue(entry, args[1]);
    u32 mask = (u32) evtGetValue(entry, args[2]);

    ItemEntry * item = itemNameToPtr(name);
    if (item != NULL)
    {
        if (on != 0)
        {
            item->flags |= mask;
        }
        else
        {
            item->flags &= ~mask;
        }
    }

    return EVT_RET_CONTINUE;
}

s32 func_800ecf80(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 on = evtGetValue(entry, args[0]);
    const char * name = (const char *) evtGetValue(entry, args[1]);
    u32 mask = (u32) evtGetValue(entry, args[2]);

    ItemEntry * item = itemNameToPtr(name);
    if (item != NULL)
    {
        if (on != 0)
        {
            iconFlagOn(item->name, mask);
        }
        else
        {
            iconFlagOff(item->name, mask);
        }
    }

    return EVT_RET_CONTINUE;
}

s32 func_800ed020(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    evtGetValue(entry, args[1]);
    evtGetValue(entry, args[2]);
    evtGetValue(entry, args[3]);
    s32 alpha = evtGetValue(entry, args[4]);

    ItemEntry * item = itemNameToPtr(name);
    if (item != NULL)
    {
        iconSetAlpha(item->name, (u8) alpha);
    }

    return EVT_RET_CONTINUE;
}

s32 func_800ed0bc(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    f32 scale = evtGetFloat(entry, args[1]);

    ItemEntry * item = itemNameToPtr(name);
    if (item != NULL)
    {
        *(f32 *) item->unknown_0x20 = scale;
    }

    return EVT_RET_CONTINUE;
}

s32 evt_item_wait_collected(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);

    if (isFirstCall)
    {
        return EVT_RET_BLOCK_WEAK;
    }

    if (func_8007bc2c(name) != 0)
    {
        return EVT_RET_BLOCK_WEAK;
    }

    return EVT_RET_CONTINUE;
}

s32 func_800ed188(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    ItemEntry * item = itemNameToPtr(name);
    evtSetValue(entry, args[1], (s32) item);
    return EVT_RET_CONTINUE;
}

s32 func_800ed1dc(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    f32 x = evtGetFloat(entry, args[1]);
    f32 y = evtGetFloat(entry, args[2]);
    f32 z = evtGetFloat(entry, args[3]);
    s32 frames = evtGetValue(entry, args[4]);
    f32 speed = evtGetFloat(entry, args[5]);
    f32 gravity = evtGetFloat(entry, args[6]);

    ItemEntry * item = itemNameToPtr(name);
    distABf(item->position.x, item->position.z, x, z);
    f32 angle = angleABf(item->position.x, item->position.z, x, z);

    if (isFirstCall)
    {
        f32 dist = distABf(item->position.x, item->position.z, x, z);
        angle = angleABf(item->position.x, item->position.z, x, z);
        f32 dy = y - item->position.y;
        if (!speed)
        {
            entry->tempS[0] = frames;
        }
        else
        {
            entry->tempS[0] = (s32) (dist / speed);
            if (entry->tempS[0] == 0)
            {
                entry->tempS[0] = 20;
            }
        }
        *(f32 *) &entry->tempS[1] = (dy / entry->tempS[0]) + (gravity * entry->tempS[0]) / 2.0f;
    }

    item->position.x += speed * sinf(angle * (PI / 180.0f));
    item->position.z += speed * -cosf(angle * (PI / 180.0f));
    item->position.y += *(f32 *) &entry->tempS[1];
    *(f32 *) &entry->tempS[1] -= gravity;
    entry->tempS[0]--;

    if (entry->tempS[0] < 0)
    {
        item->position.x = x;
        item->position.y = y;
        item->position.z = z;
        return EVT_RET_CONTINUE_WEAK;
    }

    return EVT_RET_BLOCK_WEAK;
}

s32 func_800ed468(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);

    ItemEntry * item = itemNameToPtr(name);
    if (item != NULL)
    {
        MarioWork * mario = marioGetPtr();
        Vec3 pos = mario->position;
        switch (mario->character)
        {
            case 0:
            {
                s32 dir = mario->dispDirectionCurrent > 90.0f ? 1 : -1;
                pos.x += 20.0f * dir;
                pos.y += 20.0f;
                break;
            }
            case 1:
            {
                s32 dir = mario->dispDirectionCurrent > 90.0f ? 1 : -1;
                pos.x += 20.0f * dir;
                pos.y += 20.0f;
                break;
            }
            case 2:
            {
                s32 dir = mario->dispDirectionCurrent > 90.0f ? 1 : -1;
                pos.x += 40.0f * dir;
                pos.y += 20.0f;
                break;
            }
            case 3:
            {
                s32 dir = mario->dispDirectionCurrent > 90.0f ? 1 : -1;
                pos.x += 20.0f * dir;
                pos.y += 20.0f;
                break;
            }
        }
        item->position.x = pos.x;
        item->position.y = pos.y;
        item->position.z = pos.z;
    }

    return EVT_RET_CONTINUE;
}

s32 func_800ed66c(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    ItemEntry * item = (ItemEntry *) evtGetValue(entry, args[0]);
    evtSetValue(entry, args[1], (s32) item->name);
    return EVT_RET_CONTINUE;
}

}
