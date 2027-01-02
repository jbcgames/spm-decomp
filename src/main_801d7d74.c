#include <common.h>

extern "C" {

extern void * memset(void * dst, s32 val, u32 size);
extern u8 * marioGetPtr(void);
extern s32 func_801d2304(void);
extern u8 * npcEntryFromSetupEnemy(s32 a, void * pos, s32 type, void * setup);
extern u8 * npcGetPartById(u8 * npc, s32 id);
extern s32 evtCheckID(s32 id);
extern void * npcGetScript(u8 * npc, s32 idx);
extern u8 * evtEntry(void * script, s32 a, s32 b);

s32 func_801d7d74(u8 * evt, s32 isFirstCall);

s32 func_801d7d74(u8 * evt, s32 isFirstCall)
{
    u8 setup[0x60];
    f32 pos[3];
    u8 * npc = *(u8 **)(evt + 0x168);
    u8 * child;

    marioGetPtr();
    if (isFirstCall != 0)
    {
        s32 type;
        u8 * part;
        if (func_801d2304() <= 1)
        {
            return 2;
        }
        memset(setup, 0, 0x60);
        *(s32 *)(setup + 0x04) = 4000;
        *(s32 *)(setup + 0x08) = 4000;
        *(s32 *)(setup + 0x50) = *(s32 *)(npc + 0x508);
        *(s32 *)(setup + 0x54) = *(s32 *)(npc + 0x2ec);
        *(s32 *)(setup + 0x58) = 4;
        *(f32 *)(setup + 0x5c) = *(f32 *)(npc + 0x618);
        pos[0] = *(f32 *)(evt + 0xc0);
        pos[1] = *(f32 *)(evt + 0xc4);
        pos[2] = *(f32 *)(evt + 0xc8);

        if (*(s32 *)(npc + 0x49c) == 0xc2)
        {
            type = 0x57;
        }
        else if (*(s32 *)(npc + 0x49c) == 0xc4)
        {
            type = 0x12b;
        }
        else
        {
            type = 0x180;
        }

        child = npcEntryFromSetupEnemy(0, pos, type, setup);
        *(u8 **)(evt + 0x74) = child;
        *(f32 *)(child + 0x520) = 110.0f;
        *(f32 *)(child + 0x518) = *(f32 *)(evt + 0xb8);
        *(f32 *)(child + 0x51c) = *(f32 *)(evt + 0xbc);
        part = npcGetPartById(child, 1);
        *(f32 *)(child + 0x524) = *(f32 *)(part + 0x3c);
        *(f32 *)(child + 0x528) = *(f32 *)(part + 0x40);
        *(f32 *)(part + 0x40) = 0.0f;
        *(f32 *)(part + 0x3c) = 0.0f;
        *(f32 *)(child + 0xe4) = 0.2f;
        *(f32 *)(child + 0xe8) = 0.2f;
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
