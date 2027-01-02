#include <common.h>

extern "C" {

extern void effSoftDelete(void *eff);

void func_80207b00(u8 *npc);

void func_80207b00(u8 *npc)
{
    if (*(void **)(npc + 0x544) != NULL)
    {
        effSoftDelete(*(void **)(npc + 0x544));
        *(void **)(npc + 0x544) = NULL;
    }
    if (*(void **)(npc + 0x548) != NULL)
    {
        effSoftDelete(*(void **)(npc + 0x548));
        *(void **)(npc + 0x548) = NULL;
    }
}

} // extern "C"
