#include <common.h>

extern "C" {

extern void * memset(void * dst, s32 val, u32 size);
extern s32 evtGetValue(u8 * evt, s32 expr);
extern void evtSetValue(u8 * evt, s32 expr, s32 val);
extern u8 * npcEntryFromSetupEnemy(s32 a, void * pos, s32 type, void * setup);
extern s32 irand(s32 max);
extern s32 evtCheckID(s32 id);
extern void * npcGetScript(u8 * npc, s32 idx);
extern u8 * evtEntry(void * script, s32 a, s32 b);

s32 func_802355f8(u8 * evt, s32 isFirstCall);

s32 func_802355f8(u8 * evt, s32 isFirstCall)
{
    u8 setup[0x60];
    f32 pos[3];
    s32 * args = *(s32 **)(evt + 0x14);
    u8 * npc = *(u8 **)(evt + 0x168);
    u8 * pSetup = setup;
    s32 arg0 = evtGetValue(evt, args[0]);
    s32 outVar = args[1];
    u8 * child;

    if (isFirstCall != 0)
    {
        s32 cur;
        s32 type;
        pos[0] = *(f32 *)(npc + 0x2a0);
        pos[1] = *(f32 *)(npc + 0x2a4);
        pos[2] = *(f32 *)(npc + 0x2a8);

        memset(pSetup, 0, 0x60);
        *(s32 *)(setup + 0x04) = 4000;
        *(s32 *)(setup + 0x08) = 4000;
        *(s32 *)(setup + 0x50) = *(s32 *)(npc + 0x508);
        *(s32 *)(setup + 0x54) = *(s32 *)(npc + 0x2ec);
        *(u32 *)(setup + 0x58) = 0x00ffffff;
        *(f32 *)(setup + 0x5c) = *(f32 *)(npc + 0x618);

        cur = *(s32 *)(npc + 0x49c);
        if (cur == 0x86)
        {
            type = 0x91;
        }
        else if (cur == 0x88)
        {
            type = 0x122;
        }
        else if (cur == 0x8a)
        {
            type = 0x124;
        }
        else
        {
            type = 0x174;
        }

        child = npcEntryFromSetupEnemy(0, pos, type, pSetup);
        *(u8 **)(evt + 0x74) = child;
        *(s32 *)(child + 0x2ec) = *(s32 *)(npc + 0x2ec);
        *(s32 *)(child + 0x514) = irand(0xb3);
        if (arg0 % 2 != 0)
        {
            *(s32 *)(child + 0x514) = irand(0xb3) + 0xb4;
        }
        if (arg0 == 1 && (*(s32 *)(npc + 0x520) == 0x30 || *(s32 *)(npc + 0x520) == 0x2c))
        {
            *(s32 *)(child + 0x574) = *(s32 *)(npc + 0x520);
        }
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
