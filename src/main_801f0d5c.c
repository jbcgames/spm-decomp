#include <common.h>

extern "C" {

extern u8 *npcGetPartById(u8 *npc, s32 id);
extern void evtDeleteID(s32 id);

void func_801f0d5c(u8 *npc);

void func_801f0d5c(u8 *npc)
{
    u8 *part = npcGetPartById(npc, 6);
    evtDeleteID(*(s32 *)(part + 0x2b4));
    *(s32 *)(part + 0x2b4) = -1;
}

} // extern "C"
