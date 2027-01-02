#include <common.h>

extern "C" {

extern void * memset(void * dst, s32 val, u32 size);
extern u8 * marioGetPtr(void);
extern u8 * npcIdToPtr(s32 id);
extern u8 * npcEntryFromSetupEnemy(s32 a, void * pos, s32 type, void * setup);
extern s32 evtCheckID(s32 id);
extern void * npcGetScript(u8 * npc, s32 idx);
extern u8 * evtEntry(void * script, s32 a, s32 b);

s32 func_801f8220(u8 * evt, s32 isFirstCall);

s32 func_801f8220(u8 * evt, s32 isFirstCall)
{
    u8 setup[0x60];
    f32 pos[3];
    u8 * pSetup = setup;
    u8 * child;

    marioGetPtr();
    if (isFirstCall != 0)
    {
        u8 * npc = *(u8 **)(evt + 0x168);
        u8 * parent = npcIdToPtr(*(s32 *)(npc + 0x518));
        s32 count = (parent != NULL) ? *(s32 *)(*(u8 **)(parent + 0x510) + 0x04) : 0;
        s32 type;
        s32 * work;
        s32 i;

        pos[0] = *(f32 *)(npc + 0x2a0);
        pos[1] = *(f32 *)(npc + 0x2a4);
        pos[2] = *(f32 *)(npc + 0x2a8);
        memset(setup, 0, 0x60);
        *(s32 *)(setup + 0x04) = 4000;
        *(s32 *)(setup + 0x08) = 4000;
        *(s32 *)(setup + 0x50) = *(s32 *)(npc + 0x508);
        *(s32 *)(setup + 0x54) = *(s32 *)(npc + 0x2ec);
        *(s32 *)(setup + 0x58) = 4;

        if (*(s32 *)(npc + 0x49c) == 0x9f)
        {
            type = 0xa4;
        }
        else if (*(s32 *)(npc + 0x49c) == 0xa0)
        {
            type = 0x10a;
        }
        else if (*(s32 *)(npc + 0x49c) == 0xa1)
        {
            type = 0x10b;
        }
        else
        {
            type = 0x17a;
        }

        child = npcEntryFromSetupEnemy(0, pos, type, pSetup);
        *(u8 **)(evt + 0x74) = child;
        *(s32 *)(child + 0x51c) = 1;
        *(s32 *)(child + 0x518) = *(s32 *)(npc + 0x00);
        *(s32 *)(child + 0x510) = *(s32 *)(npc + 0x510);
        *(s32 *)(evt + 0x78) = *(s32 *)(child + 0x390);
        work = *(s32 **)(child + 0x510);
        for (i = 0; i < count; i++)
        {
            if (npcIdToPtr(work[i + 2]) == NULL)
            {
                work[i + 2] = *(s32 *)(child + 0x00);
                work[0]++;
                break;
            }
        }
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

    return 2;
}

} // extern "C"
