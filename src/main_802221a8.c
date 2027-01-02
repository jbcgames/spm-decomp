#include <common.h>

extern "C" {

extern void evtDeleteID(s32 id);
extern u8 *npcIdToPtr(s32 id);

void func_802221a8(u8 *npc);

void func_802221a8(u8 *npc)
{
    u8 *other;

    if (*(s32 *)(npc + 0x528) != 0)
    {
        evtDeleteID(*(s32 *)(npc + 0x528));
        *(s32 *)(npc + 0x528) = 0;
    }
    other = npcIdToPtr(*(s32 *)(npc + 0x530));
    if (other != NULL)
    {
        *(u32 *)(other + 8) |= 0x80000000U;
    }
}

} // extern "C"
