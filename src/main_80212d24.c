#include <common.h>

extern "C" {

extern void *lbl_805aea08;
extern void evtDeleteID(s32 id);
extern void __memFree(s32 heap, void *ptr);

void func_80212d24(u8 *npc);

void func_80212d24(u8 *npc)
{
    if (*(s32 *)(npc + 0x514) != 0)
    {
        evtDeleteID(*(s32 *)(npc + 0x514));
        *(s32 *)(npc + 0x514) = 0;
        __memFree(1, lbl_805aea08);
        lbl_805aea08 = NULL;
    }
}

} // extern "C"
