#include <common.h>

extern "C" {

extern void effDelete(void *p);

void func_801f3f14(u8 *npc);

void func_801f3f14(u8 *npc)
{
    if (*(void **)(npc + 0x524) != NULL) {
        effDelete(*(void **)(npc + 0x524));
        *(void **)(npc + 0x524) = NULL;
    }
}

} // extern "C"
