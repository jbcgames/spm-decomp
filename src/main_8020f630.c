#include <common.h>

extern "C" {

extern void evtDeleteID(s32 id);

void func_8020f630(u8 *npc);

void func_8020f630(u8 *npc)
{
    if (*(s32 *)(npc + 0x520) != 0) {
        evtDeleteID(*(s32 *)(npc + 0x520));
        *(s32 *)(npc + 0x520) = 0;
    }
}

} // extern "C"
