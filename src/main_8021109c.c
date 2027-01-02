#include <common.h>

extern "C" {

extern void effDelete(void *eff);
extern void __memFree(s32 heap, void *ptr);

void func_8021109c(u8 *npc);

void func_8021109c(u8 *npc)
{
    if (*(void **)(npc + 0x514) != NULL)
    {
        effDelete(*(void **)(npc + 0x514));
        *(void **)(npc + 0x514) = NULL;
    }
    if (*(void **)(npc + 0x528) != NULL)
    {
        __memFree(1, *(void **)(npc + 0x528));
        *(void **)(npc + 0x528) = NULL;
    }
}

} // extern "C"
