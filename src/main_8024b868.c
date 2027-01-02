#include <common.h>

extern "C" {

extern void evtDeleteID(s32 id);

void func_8024b868(u8 *npc);

void func_8024b868(u8 *npc)
{
    if (*(s32 *)(npc + 0x518) != 0) {
        evtDeleteID(*(s32 *)(npc + 0x518));
        *(s32 *)(npc + 0x518) = 0;
    }
}

} // extern "C"
