#include <common.h>

extern "C" {

extern void evtDeleteID(s32 id);

void func_8024b8ac(u8 *npc);

void func_8024b8ac(u8 *npc)
{
    if (*(s32 *)(npc + 0x51c) != 0) {
        evtDeleteID(*(s32 *)(npc + 0x51c));
        *(s32 *)(npc + 0x51c) = 0;
    }
}

} // extern "C"
