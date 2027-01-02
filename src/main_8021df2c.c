#include <common.h>

extern "C" {

extern void evtDeleteID(s32 id);
extern u8 *npcIdToPtr(s32 id);
extern void func_801aaca4(u8 *npc);

void func_8021df2c(u8 *npc);

void func_8021df2c(u8 *npc)
{
    if (*(s32 *)(npc + 0x510) != 0)
    {
        evtDeleteID(*(s32 *)(npc + 0x510));
        *(s32 *)(npc + 0x510) = 0;
    }
    if (*(s32 *)(npc + 0x514) != 0)
    {
        evtDeleteID(*(s32 *)(npc + 0x514));
        *(s32 *)(npc + 0x514) = 0;
    }
    if (*(s32 *)(npc + 0x534) != 0)
    {
        u8 *other = npcIdToPtr(*(s32 *)(npc + 0x534));
        if (other != NULL && *(s32 *)(other + 0x524) == 0)
        {
            *(s32 *)(other + 0x524) = 0;
            func_801aaca4(other);
        }
    }
}

} // extern "C"
