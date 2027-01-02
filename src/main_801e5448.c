#include <common.h>

extern "C" {

typedef struct Npc801e5448 {
    u8 pad[0x524];
    s32 ids[3];
} Npc801e5448;

extern u8 *npcIdToPtr(s32 id);
extern u8 *npcGetPartById(u8 *npc, s32 partId);
extern void spsndSFXOff(s32 sfx);

void func_801e5448(Npc801e5448 *npc);

void func_801e5448(Npc801e5448 *npc)
{
    s32 i;
    u8 *part;

    for (i = 0; i < 3; i++)
    {
        if (npc->ids[i] != 0)
        {
            u8 *other = npcIdToPtr(npc->ids[i]);
            if (other != NULL)
            {
                *(s32 *)(other + 0x510) = 2;
            }
            npc->ids[i] = 0;
        }
    }
    part = npcGetPartById((u8 *)npc, 1);
    if (*(s32 *)(part + 0x2cc) != -1)
    {
        spsndSFXOff(*(s32 *)(part + 0x2cc));
        *(s32 *)(part + 0x2cc) = -1;
    }
    if (*(s32 *)(part + 0x2c8) != -1)
    {
        spsndSFXOff(*(s32 *)(part + 0x2c8));
        *(s32 *)(part + 0x2c8) = -1;
    }
}

} // extern "C"
