#include <common.h>

extern "C" {

extern void effDelete(void *p);

void func_80232a74(u8 *npc);

void func_80232a74(u8 *npc)
{
    effDelete(*(void **)(npc + 0x524));
    *(void **)(npc + 0x524) = NULL;
}

} // extern "C"
