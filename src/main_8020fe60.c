#include <common.h>

extern "C" {

extern void effSoftDelete(void *p);

void func_8020fe60(u8 *npc);

void func_8020fe60(u8 *npc)
{
    if (*(void **)(npc + 0x510) != NULL) {
        effSoftDelete(*(void **)(npc + 0x510));
        *(void **)(npc + 0x510) = NULL;
    }
}

} // extern "C"
