#include <common.h>

extern "C" {

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3Local;

extern void * memset(void * dst, s32 val, u32 size);
extern u8 * npcEntryFromSetupEnemy(s32 id, Vec3Local * pos, s32 tribeId, void * setup);
extern void evtSetValue(u8 * evt, s32 var, s32 val);
extern s32 evtCheckID(s32 id);
extern void * npcGetScript(u8 * npc, s32 idx);
extern u8 * evtEntry(void * script, s32 a, s32 b);

s32 func_80224230(u8 * evt, s32 isFirstCall);

s32 func_80224230(u8 * evt, s32 isFirstCall)
{
    s32 * args = *(s32 **)(evt + 0x14);
    u8 * npc = *(u8 **)(evt + 0x168);

    if (isFirstCall != 0)
    {
        Vec3Local pos;
        u8 setup[0x60];

        pos.x = *(f32 *)(npc + 0x2a0);
        pos.y = *(f32 *)(npc + 0x2a4);
        pos.z = *(f32 *)(npc + 0x2a8);
        pos.y += 45.0f;
        pos.x += 48.0f * (f32)(*(s32 *)(npc + 0x508));

        memset(setup, 0, sizeof(setup));
        *(s32 *)(setup + 0x04) = 4000;
        *(s32 *)(setup + 0x08) = 4000;
        *(s32 *)(setup + 0x50) = *(s32 *)(npc + 0x508);
        *(s32 *)(setup + 0x54) = *(s32 *)(npc + 0x2ec);
        *(s32 *)(setup + 0x58) = 4;

        u8 * child = npcEntryFromSetupEnemy(0, &pos, 0x17, setup);
        *(u32 *)(child + 0x08) &= ~0x10;
        *(s32 *)(child + 0x510) = *(s32 *)(evt + 0x158);
        *(s32 *)(child + 0x518) = *(s32 *)(npc + 0x00);
        evtSetValue(evt, args[0], (s32)(child + 0x24));

        if (*(u8 **)(npc + 0x520) == NULL)
            *(u8 **)(npc + 0x520) = child;
        else if (*(u8 **)(npc + 0x524) == NULL)
            *(u8 **)(npc + 0x524) = child;
        else if (*(u8 **)(npc + 0x528) == NULL)
            *(u8 **)(npc + 0x528) = child;
        else if (*(u8 **)(npc + 0x52c) == NULL)
            *(u8 **)(npc + 0x52c) = child;
        else if (*(u8 **)(npc + 0x530) == NULL)
            *(u8 **)(npc + 0x530) = child;
        else if (*(u8 **)(npc + 0x534) == NULL)
            *(u8 **)(npc + 0x534) = child;
        else if (*(u8 **)(npc + 0x538) == NULL)
            *(u8 **)(npc + 0x538) = child;
        else if (*(u8 **)(npc + 0x53c) == NULL)
            *(u8 **)(npc + 0x53c) = child;
        else if (*(u8 **)(npc + 0x540) == NULL)
            *(u8 **)(npc + 0x540) = child;
        else if (*(u8 **)(npc + 0x544) == NULL)
            *(u8 **)(npc + 0x544) = child;

        *(u8 **)(evt + 0x74) = child;
        *(s32 *)(evt + 0x78) = *(s32 *)(child + 0x390);
    }

    {
        s32 id = *(s32 *)(evt + 0x78);
        u8 * child = *(u8 **)(evt + 0x74);
        if (id != 0)
        {
            if (evtCheckID(id) != 0)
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
    }

    return 0;
}

} // extern "C"
