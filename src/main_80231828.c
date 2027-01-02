#include <common.h>

extern "C" {

extern void evtDeleteID(s32 id);

void func_80231828(u8 *npc);

void func_80231828(u8 *npc)
{
    evtDeleteID(*(s32 *)(npc + 0x518));
    *(s32 *)(npc + 0x518) = 0;
    evtDeleteID(*(s32 *)(npc + 0x514));
    *(s32 *)(npc + 0x514) = 0;
}

} // extern "C"
