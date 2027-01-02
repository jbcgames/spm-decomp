#include <common.h>

extern "C" {

extern u8 *npcIdToPtr(s32 id);
extern u8 *npcGetPartById(u8 *npc, s32 partId);
extern void func_801aaca4(u8 *npc);

void func_80200e78(u8 *npc);

void func_80200e78(u8 *npc)
{
    if (*(s32 *)(npc + 0x52c) != 0)
    {
        u8 *other = npcIdToPtr(*(s32 *)(npc + 0x52c));
        if (other != NULL)
        {
            *(s32 *)(other + 0x530) = 0;
            if (npcGetPartById(other, 1) != NULL)
            {
                *(u32 *)(npcGetPartById(other, 1) + 0x30) |= 0x80000000U;
            }
            func_801aaca4(other);
        }
        *(s32 *)(npc + 0x52c) = 0;
    }
}

} // extern "C"
