#include <common.h>

extern "C" {

extern void effSoftDelete(void *eff);
extern void spsndSFXOff(s32 id);

void func_80233aa0(u8 *npc);

void func_80233aa0(u8 *npc)
{
    if (*(void **)(npc + 0x510) != NULL)
    {
        effSoftDelete(*(void **)(npc + 0x510));
        *(void **)(npc + 0x510) = NULL;
    }
    if (*(u32 *)(npc + 0x514) != 0xffffffffU)
    {
        spsndSFXOff(*(s32 *)(npc + 0x514));
        *(s32 *)(npc + 0x514) = -1;
    }
}

} // extern "C"
