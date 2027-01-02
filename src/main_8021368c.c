#include <common.h>

extern "C" {

extern void * memset(void * dst, s32 val, u32 size);
extern s32 evtGetValue(u8 * evt, s32 expr);
extern u8 * marioGetPtr(void);
extern s32 irand(s32 max);
extern u8 * npcEntryFromSetupEnemy(s32 a, void * pos, s32 type, void * setup);
extern void npcFinishFlipInstant(u8 * npc);
extern s32 evtCheckID(s32 id);
extern void * npcGetScript(u8 * npc, s32 idx);
extern u8 * evtEntry(void * script, s32 a, s32 b);

s32 func_8021368c(u8 * evt, s32 isFirstCall);

s32 func_8021368c(u8 * evt, s32 isFirstCall)
{
    u8 setup[0x60];
    f32 pos[3];
    u8 * npc;
    u8 * child;
    u8 * pSetup;
    u8 * mario;

    evtGetValue(evt, **(s32 **)(evt + 0x14));
    npc = *(u8 **)(evt + 0x168);
    pSetup = setup;
    mario = marioGetPtr();

    if (isFirstCall != 0)
    {
        pos[0] = *(f32 *)(mario + 0x5c);
        pos[1] = *(f32 *)(mario + 0x60);
        pos[2] = *(f32 *)(mario + 0x64);
        pos[1] = 150.0f + (f32)irand(0x64);
        pos[0] += (f32)irand(0x12c) - 150.0f;
        pos[2] = (f32)irand(0x64) - 50.0f;

        memset(pSetup, 0, 0x60);
        *(s32 *)(setup + 0x04) = 4000;
        *(s32 *)(setup + 0x08) = 4000;
        *(s32 *)(setup + 0x50) = *(s32 *)(npc + 0x508);
        *(s32 *)(setup + 0x54) = *(s32 *)(npc + 0x2ec);
        *(u32 *)(setup + 0x58) = 0x00ffffff;
        *(f32 *)(setup + 0x5c) = *(f32 *)(npc + 0x618);

        child = npcEntryFromSetupEnemy(0, pos, 0x25, pSetup);
        *(u8 **)(evt + 0x74) = child;
        *(s32 *)(child + 0x2ec) = 0;
        npcFinishFlipInstant(child);
        *(s32 *)(evt + 0x78) = *(s32 *)(child + 0x390);
        *(s32 *)(child + 0x518) = 7;
        *(s32 *)(child + 0x510) = -1;
        *(u32 *)(child + 0x0c) |= 0x800000;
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
