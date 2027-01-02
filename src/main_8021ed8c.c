#include <common.h>

extern "C" {

extern void evtDeleteID(s32 id);
extern void func_801cc644(u8 *npc, u8 *part, s32 arg);

void func_8021ed8c(u8 *npc, u8 *part, s32 arg);

void func_8021ed8c(u8 *npc, u8 *part, s32 arg)
{
    *(s32 *)(npc + 0x530) = 1;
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
    func_801cc644(npc, part, arg);
}

} // extern "C"
