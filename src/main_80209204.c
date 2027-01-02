#include <common.h>

extern "C" {

extern void effDelete(void *p);

void func_80209204(u8 *npc);

void func_80209204(u8 *npc)
{
    if (*(void **)(npc + 0x514) != NULL) {
        effDelete(*(void **)(npc + 0x514));
        *(void **)(npc + 0x514) = NULL;
    }
}

} // extern "C"
