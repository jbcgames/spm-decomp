#include <common.h>

extern "C" {

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3Local;

extern u8 * npcGetWorkPtr(void);
extern u8 * npcGetPartById(u8 * npc, s32 id);
extern void evtSetValue(u8 * evt, s32 var, s32 val);
extern s32 irand(s32 max);
extern void func_801b4fcc(u8 * part, Vec3Local * outPos);

s32 func_80232b40(u8 * evt);

s32 func_80232b40(u8 * evt)
{
    s32 * args = *(s32 **)(evt + 0x14);
    u8 * npc = *(u8 **)(evt + 0x168);
    s32 outVar = args[0];
    u8 * wp = npcGetWorkPtr();
    u8 * p1 = npcGetPartById(npc, 1);

    if (*(f32 *)(p1 + 0xf8) < 0.2f)
    {
        evtSetValue(evt, outVar, 0);
        return 2;
    }

    if (*(s32 *)(wp + 0x40) != 0)
    {
        evtSetValue(evt, outVar, 1);
        return 2;
    }

    if (*(s32 *)(wp + 0x38) != 0 && irand(99) < 33)
    {
        evtSetValue(evt, outVar, 1);
        return 2;
    }

    if (*(s32 *)(wp + 0x3c) != 0 && irand(99) < 50)
    {
        evtSetValue(evt, outVar, 1);
        return 2;
    }

    if (*(s32 *)(wp + 0x44) != 0 && irand(99) < 25)
    {
        evtSetValue(evt, outVar, 1);
        return 2;
    }

    if (*(f32 *)(npcGetPartById(npc, 1) + 0xf8) >= 1.0f)
    {
        u8 * wp2 = npcGetWorkPtr();
        s32 count = *(s32 *)(wp2 + 0x04);
        u8 * entry = *(u8 **)(wp2 + 0x08);
        u8 * found = NULL;
        for (s32 i = 0; i < count; i++, entry += 0x748)
        {
            u32 flags = *(u32 *)(entry + 0x08);
            if ((flags & 1) != 0 && (flags & 0x80000000) == 0 && *(s32 *)(entry + 0x49c) == 0x147)
            {
                found = entry;
                break;
            }
        }

        if (found != NULL)
        {
            Vec3Local pos;
            func_801b4fcc(npcGetPartById(found, 2), &pos);
            if (__fabsf(pos.x - *(f32 *)(npc + 0x2a0)) > 100.0f)
            {
                *(s32 *)(npc + 0x51c) -= (s32)(1000.0f * *(f32 *)(npc + 0x444));
                if (*(s32 *)(npc + 0x51c) <= 0)
                {
                    *(s32 *)(npc + 0x51c) = 0;
                    evtSetValue(evt, outVar, 1);
                    return 2;
                }
            }
        }
    }

    evtSetValue(evt, outVar, 0);
    return 2;
}

} // extern "C"
