#include <common.h>

extern "C" {

extern void spsndSFXOff(s32 id);
extern void effSoftDelete(void *eff);

void func_801e8764(u8 *npc);

void func_801e8764(u8 *npc)
{
    if (*(s32 *)(npc + 0x530) != -1)
    {
        spsndSFXOff(*(s32 *)(npc + 0x530));
        *(s32 *)(npc + 0x530) = -1;
    }
    if (*(s32 *)(npc + 0x538) != -1)
    {
        spsndSFXOff(*(s32 *)(npc + 0x538));
        *(s32 *)(npc + 0x538) = -1;
    }
    if (*(void **)(npc + 0x52c) != NULL)
    {
        effSoftDelete(*(void **)(npc + 0x52c));
        *(void **)(npc + 0x52c) = NULL;
    }
    *(s32 *)(npc + 0x53c) = 0;
}

} // extern "C"
