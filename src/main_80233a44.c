#include <common.h>

extern "C" {

extern u8 *npcIdToPtr(s32 id);

void func_80233a44(u8 *npc);

void func_80233a44(u8 *npc)
{
    u8 *other = npcIdToPtr(*(s32 *)(npc + 0x540));

    if (other != NULL)
    {
        (*(s32 *)(other + 0x53c))--;
    }
    other = npcIdToPtr(*(s32 *)(npc + 0x544));
    if (other != NULL)
    {
        *(s32 *)(other + 0x51c) = 1;
    }
}

} // extern "C"
