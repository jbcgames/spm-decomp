#include <common.h>

extern "C" {

extern void evtDeleteID(s32 id);

void func_801d25f4(u8 *npc);

void func_801d25f4(u8 *npc)
{
    if (*(s32 *)(npc + 0x538) != 0) {
        evtDeleteID(*(s32 *)(npc + 0x538));
        *(s32 *)(npc + 0x538) = 0;
    }
}

} // extern "C"
