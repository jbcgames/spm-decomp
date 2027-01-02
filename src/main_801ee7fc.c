#include <common.h>

extern "C" {

extern void * memset(void * dst, s32 val, u32 size);
extern s32 evtGetValue(u8 * evt, s32 expr);
extern void evtSetValue(u8 * evt, s32 expr, s32 val);
extern u8 * npcGetPartById(u8 * npc, s32 id);
extern void func_801b4fcc(u8 * part, void * pos);
extern s32 irand(s32 max);
extern u8 * npcEntryFromSetupEnemy(s32 a, void * pos, s32 type, void * setup);
extern s32 evtCheckID(s32 id);
extern void * npcGetScript(u8 * npc, s32 idx);
extern u8 * evtEntry(void * script, s32 a, s32 b);

s32 func_801ee7fc(u8 * evt, s32 isFirstCall);

s32 func_801ee7fc(u8 * evt, s32 isFirstCall)
{
    u8 setup[0x60];
    f32 pos[3];
    s32 * args = *(s32 **)(evt + 0x14);
    s32 outVar = args[0];
    s32 val = evtGetValue(evt, args[1]);
    u8 * npc = *(u8 **)(evt + 0x168);
    u8 * pSetup = setup;
    u8 * child;

    if (isFirstCall != 0)
    {
        func_801b4fcc(npcGetPartById(npc, 1), pos);
        pos[0] += (f32)(irand(0x50) - 0x28);
        pos[2] += (f32)(irand(0x50) - 0x28);

        memset(pSetup, 0, 0x60);
        *(s32 *)(setup + 0x04) = 4000;
        *(s32 *)(setup + 0x08) = 4000;
        *(s32 *)(setup + 0x50) = *(s32 *)(npc + 0x508);
        *(s32 *)(setup + 0x54) = 0;
        *(u32 *)(setup + 0x58) = 0x00ffffff;
        *(f32 *)(setup + 0x5c) = *(f32 *)(npc + 0x618);
        *(s32 *)(setup + 0x10) = val;
        *(s32 *)(setup + 0x14) = 0;

        child = npcEntryFromSetupEnemy(0, pos, 0x100, pSetup);
        *(u8 **)(evt + 0x74) = child;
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
        *(f32 *)(child + 0x3bc) = 0.0f;
        *(u32 *)(child + 0x46c) |= 0x100;
        evtSetValue(evt, outVar, *(s32 *)(child + 0x00));
        return 2;
    }

    return 0;
}

} // extern "C"
