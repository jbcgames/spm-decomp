#include <common.h>

extern "C" {

extern void evtDeleteID(s32 id);

void func_80203c38(u8 *npc);

void func_80203c38(u8 *npc)
{
    if (*(s32 *)(npc + 0x514) != 0) {
        evtDeleteID(*(s32 *)(npc + 0x514));
        *(s32 *)(npc + 0x514) = 0;
    }
}

} // extern "C"
