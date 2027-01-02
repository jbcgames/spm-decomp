#include <common.h>

extern "C" {

extern void evtDeleteID(s32 id);

void func_80217774(u8 *npc);

void func_80217774(u8 *npc)
{
    if (*(s32 *)(npc + 0x510) != 0) {
        evtDeleteID(*(s32 *)(npc + 0x510));
        *(s32 *)(npc + 0x510) = 0;
    }
}

} // extern "C"
