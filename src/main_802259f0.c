#include <common.h>

extern "C" {

extern void * memset(void * dst, s32 val, u32 size);
extern s32 evtGetValue(u8 * evt, s32 expr);
extern u8 * npcIdToPtr(s32 id);
extern u8 * npcEntryFromSetupEnemy(s32 a, void * pos, s32 type, void * setup);
extern u8 * npcGetPartById(u8 * npc, s32 id);
extern s32 evtCheckID(s32 id);
extern void * npcGetScript(u8 * npc, s32 idx);
extern u8 * evtEntry(void * script, s32 a, s32 b);

s32 func_802259f0(u8 * evt, s32 isFirstCall);

s32 func_802259f0(u8 * evt, s32 isFirstCall)
{
    u8 setup[0x60];
    f32 pos[3];
    s32 * args = *(s32 **)(evt + 0x14);
    s32 * work = NULL;
    s32 idx = evtGetValue(evt, args[0]);
    s32 npcId = evtGetValue(evt, args[1]);
    u8 * pSetup = setup;
    u8 * npc = npcIdToPtr(npcId);
    u8 * child;

    if (npc != NULL)
    {
        work = *(s32 **)(npc + 0x514);
    }

    if (isFirstCall != 0)
    {
        u8 * part;
        if (npc == NULL || work == NULL)
        {
            return 2;
        }
        if (work[idx] == 1)
        {
            return 2;
        }
        if (work[idx + 3] == 1)
        {
            return 2;
        }
        pos[0] = *(f32 *)(npc + 0x2a0);
        pos[1] = *(f32 *)(npc + 0x2a4);
        pos[2] = *(f32 *)(npc + 0x2a8);

        memset(setup, 0, 0x60);
        *(s32 *)(setup + 0x04) = 4000;
        *(s32 *)(setup + 0x08) = 4000;
        *(s32 *)(setup + 0x50) = *(s32 *)(npc + 0x508);
        *(s32 *)(setup + 0x54) = *(s32 *)(npc + 0x2ec);
        *(s32 *)(setup + 0x58) = 4;

        child = npcEntryFromSetupEnemy(0, pos, 0xb4, pSetup);
        *(u8 **)(evt + 0x74) = child;
        *(s32 *)(evt + 0x78) = *(s32 *)(child + 0x390);
        part = npcGetPartById(child, 1);
        *(u32 *)(child + 0x88) |= 0x480;
        *(u32 *)(part + 0x2c) |= 6;
        *(s32 *)(child + 0x514) = 0;
        *(s32 *)(child + 0x518) = idx;
        *(s32 *)(child + 0x510) = *(s32 *)(npc + 0x00);
        work[idx + 9] = *(s32 *)(child + 0x00);
        work[idx + 6] = 1;
        work[idx + 3] = 1;
    }

    child = *(u8 **)(evt + 0x74);
    if (*(s32 *)(evt + 0x78) != 0)
    {
        if (evtCheckID(*(s32 *)(evt + 0x78)) != 0)
        {
            return 0;
        }
        *(s32 *)(evt + 0x78) = 0;
    }

    if (*(s32 *)(evt + 0x78) == 0)
    {
        u8 * e = evtEntry(npcGetScript(child, 1), 0, 0x20);
        *(u8 **)(e + 0x168) = child;
        *(s32 *)(child + 0x394) = *(s32 *)(e + 0x158);
        *(s32 *)(child + 0x42c) = 0;
        *(s32 *)(child + 0x428) = 0;
        return 2;
    }

    return 0;
}

} // extern "C"
