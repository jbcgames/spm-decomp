#include <common.h>

extern "C" {

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3Local;

extern void * marioGetPtr(void);
extern f32 func_801c38a4(u8 * npc);
extern f32 func_801c38b4(u8 * npc);
extern void * memset(void * dst, s32 val, u32 size);
extern s32 irand(s32 max);
extern u8 * npcEntryFromSetupEnemy(s32 id, Vec3Local * pos, s32 tribeId, void * setup);
extern s32 evtCheckID(s32 id);
extern void * npcGetScript(u8 * npc, s32 idx);
extern u8 * evtEntry(void * script, s32 a, s32 b);

s32 func_8024b198(u8 * evt, s32 isFirstCall);

s32 func_8024b198(u8 * evt, s32 isFirstCall)
{
    marioGetPtr();
    u8 * npc = *(u8 **)(evt + 0x168);

    if (isFirstCall != 0)
    {
        Vec3Local pos;
        u8 setup[0x60];

        pos.x = *(f32 *)(npc + 0x2a0);
        pos.y = *(f32 *)(npc + 0x2a4);
        pos.z = *(f32 *)(npc + 0x2a8);

        pos.x += (f32)(*(s32 *)(npc + 0x508)) * (0.5f * (func_801c38a4(npc) - 10.0f));
        pos.y += 0.5f * func_801c38b4(npc);
        pos.z += 2.0f;

        memset(setup, 0, sizeof(setup));
        *(s32 *)(setup + 0x04) = 4000;
        *(s32 *)(setup + 0x08) = 4000;
        *(s32 *)(setup + 0x50) = *(s32 *)(npc + 0x508);
        *(s32 *)(setup + 0x54) = *(s32 *)(npc + 0x2ec);
        *(s32 *)(setup + 0x58) = 4;

        s32 tribeId;
        switch (*(s32 *)(npc + 0x49c))
        {
            case 0x1be:
                switch (irand(2))
                {
                    case 0: tribeId = 0x1a0; break;
                    case 1: tribeId = 0x1a1; break;
                    default: tribeId = 0x1a2; break;
                }
                break;
            case 0x1bc:
                tribeId = 0x19e;
                break;
            case 0x1ba:
                tribeId = 0x19c;
                break;
            default:
                tribeId = 0x19a;
                break;
        }

        u8 * child = npcEntryFromSetupEnemy(0, &pos, tribeId, setup);
        if (*(s32 *)(npc + 0x2ec) == 0)
        {
            *(u32 *)(child + 0x08) |= 0x10000;
        }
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
