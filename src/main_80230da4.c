#include <common.h>

extern "C" {

extern void effSoftDelete(void *eff);
extern u8 *npcGetPartById(u8 *npc, s32 id);
extern void spsndSFXOff(s32 sfxId);

void func_80230da4(u8 *npc);

void func_80230da4(u8 *npc)
{
    u8 *part;

    if (*(void **)(npc + 0x544) != NULL)
    {
        effSoftDelete(*(void **)(npc + 0x544));
        *(void **)(npc + 0x544) = NULL;
    }

    part = npcGetPartById(npc, 1);
    if (*(s32 *)(part + 0x2a8) != -1)
    {
        spsndSFXOff(*(s32 *)(part + 0x2a8));
        *(s32 *)(part + 0x2a8) = -1;
    }

    part = npcGetPartById(npc, 0x12);
    if (part != NULL)
    {
        *(u32 *)(part + 0x2c) |= 6U;
    }
    part = npcGetPartById(npc, 0x13);
    if (part != NULL)
    {
        *(u32 *)(part + 0x2c) |= 6U;
    }
    part = npcGetPartById(npc, 0x14);
    if (part != NULL)
    {
        *(u32 *)(part + 0x2c) |= 6U;
    }
    part = npcGetPartById(npc, 0x15);
    if (part != NULL)
    {
        *(u32 *)(part + 0x2c) |= 6U;
    }
}

} // extern "C"
