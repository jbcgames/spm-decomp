#include <common.h>

extern "C" {

extern u8 *npcIdToPtr(s32 id);
extern void func_801cce10(u8 *npc, s32 b, s32 c);

void func_801fb620(u8 *npc, s32 b, s32 c);

void func_801fb620(u8 *npc, s32 b, s32 c)
{
    u8 *other = npcIdToPtr(*(s32 *)(npc + 0x514));

    *(s32 *)(npc + 0x528) = 1;
    *(s32 *)(npc + 0x52c) = 1;
    *(u32 *)(npc + 0x398) |= 1U;
    if (other != NULL)
    {
        *(s32 *)(other + 0x524) = 1;
    }
    func_801cce10(npc, b, c);
}

} // extern "C"
