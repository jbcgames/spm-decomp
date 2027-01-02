#include <common.h>

extern "C" {

extern void * memset(void * dst, s32 val, u32 size);
extern s32 irand(s32 max);
extern u8 * npcEntryFromSetupEnemy(s32 a, void * pos, s32 type, void * setup);
extern void func_801ca2d8(u8 * npc);
extern void func_800c7944(s32 a, f32 x, f32 y, f32 z);
extern s32 evtCheckID(s32 id);
extern void * npcGetScript(u8 * npc, s32 idx);
extern u8 * evtEntry(void * script, s32 a, s32 b);
extern void evtSetValue(u8 * evt, s32 expr, s32 val);

s32 func_8022ecc4(u8 * evt, s32 isFirstCall);

s32 func_8022ecc4(u8 * evt, s32 isFirstCall)
{
    u8 setup[0x60];
    f32 pos[3];
    u8 * npc = *(u8 **)(evt + 0x168);
    s32 outVar = **(s32 **)(evt + 0x14);
    u8 * pSetup = setup;
    u8 * child;

    if (isFirstCall != 0)
    {
        pos[0] = *(f32 *)(npc + 0x2a0);
        pos[1] = *(f32 *)(npc + 0x2a4);
        pos[2] = *(f32 *)(npc + 0x2a8);
        pos[1] += 200.0f;
        pos[0] = (f32)(irand(0x190) - 0xc8);

        memset(pSetup, 0, 0x60);
        *(s32 *)(setup + 0x04) = 4000;
        *(s32 *)(setup + 0x08) = 4000;
        *(s32 *)(setup + 0x50) = *(s32 *)(npc + 0x508);
        *(s32 *)(setup + 0x54) = *(s32 *)(npc + 0x2ec);
        *(u32 *)(setup + 0x58) = 0x00ffffff;
        *(f32 *)(setup + 0x5c) = *(f32 *)(npc + 0x618);

        child = npcEntryFromSetupEnemy(0, pos, *(s32 *)(npc + 0x528), pSetup);
        *(u8 **)(evt + 0x74) = child;
        *(s32 *)(child + 0x2ec) = 0;
        *(s32 *)(child + 0x508) = *(s32 *)(npc + 0x508);
        func_801ca2d8(child);
        if (*(s32 *)(npc + 0x2ec) == 1)
        {
            *(f32 *)(child + 0x3c4) = 270.0f;
        }
        func_800c7944(0, *(f32 *)(child + 0x2a0), *(f32 *)(child + 0x2a4) + 10.0f, *(f32 *)(child + 0x2a8) - 1.0f);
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
        evtSetValue(evt, outVar, *(s32 *)(child + 0x00));
        return 2;
    }

    return 0;
}

} // extern "C"
