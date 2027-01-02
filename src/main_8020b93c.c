#include <common.h>

extern "C" {

extern void * memset(void * dst, s32 val, u32 size);
extern u8 * marioGetPtr(void);
extern u8 * npcGetPartById(u8 * npc, s32 id);
extern u8 * npcEntryFromSetupEnemy(s32 a, void * pos, s32 type, void * setup);
extern s32 evtCheckID(s32 id);
extern void * npcGetScript(u8 * npc, s32 idx);
extern u8 * evtEntry(void * script, s32 a, s32 b);

s32 func_8020b93c(u8 * evt, s32 isFirstCall);

s32 func_8020b93c(u8 * evt, s32 isFirstCall)
{
    u8 setup[0x60];
    f32 pos[3];
    u8 * npc = *(u8 **)(evt + 0x168);
    u8 * pSetup = setup;
    u8 * child;

    marioGetPtr();
    if (isFirstCall != 0)
    {
        u8 * part = npcGetPartById(npc, 2);
        s32 type = (*(s32 *)(npc + 0x49c) == 0x128) ? 0x8b : 0x1b2;

        pos[0] = *(f32 *)(part + 0x08);
        pos[1] = *(f32 *)(part + 0x0c);
        pos[2] = *(f32 *)(part + 0x10);
        pos[1] += 10.0f;
        if (*(s32 *)(npc + 0x2ec) == 0)
        {
            pos[0] -= (f32)(*(s32 *)(npc + 0x508) * 50);
        }

        memset(setup, 0, 0x60);
        *(s32 *)(setup + 0x04) = 4000;
        *(s32 *)(setup + 0x08) = 4000;
        *(s32 *)(setup + 0x50) = *(s32 *)(npc + 0x508);
        *(s32 *)(setup + 0x54) = *(s32 *)(npc + 0x2ec);
        *(s32 *)(setup + 0x58) = 4;
        *(f32 *)(setup + 0x5c) = *(f32 *)(npc + 0x618);

        child = npcEntryFromSetupEnemy(0, pos, type, pSetup);
        *(u8 **)(evt + 0x74) = child;
        *(s32 *)(child + 0x518) = 0xb4;
        *(s32 *)(child + 0x51c) = *(s32 *)(npc + 0x508) * 1000;
        *(s32 *)(child + 0x520) = (s32)*(f32 *)(npc + 0x2a4);
        *(s32 *)(child + 0x524) = 0;
        *(s32 *)(child + 0x510) = *(s32 *)(npc + 0x00);
        *(s32 *)(evt + 0x78) = *(s32 *)(child + 0x390);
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
