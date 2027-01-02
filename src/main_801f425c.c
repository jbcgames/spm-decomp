#include <common.h>

extern "C" {

extern void effDelete(void *eff);
extern void spsndSFXOff(s32 id);

void func_801f425c(u8 *npc);

void func_801f425c(u8 *npc)
{
    if (*(void **)(npc + 0x518) != NULL)
    {
        effDelete(*(void **)(npc + 0x518));
        *(void **)(npc + 0x518) = NULL;
    }
    if (*(u32 *)(npc + 0x51c) != 0xffffffffU)
    {
        spsndSFXOff(*(s32 *)(npc + 0x51c));
        *(s32 *)(npc + 0x51c) = -1;
    }
}

} // extern "C"
