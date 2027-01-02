#include <common.h>

extern "C" {

extern u8 lbl_8047a9f8[];
extern u8 lbl_8047a978[];
extern u8 *npcIdToPtr(s32 id);

void func_801fae0c(u8 *npc);

void func_801fae0c(u8 *npc)
{
    u8 *other = npcIdToPtr(*(s32 *)(npc + 0x514));

    if (other != NULL)
    {
        *(s32 *)(other + 0x51c) = 0;
        if (*(s32 *)(npc + 0x518) == 0)
        {
            *(s32 *)(other + 0x524) = 1;
            *(void **)(other + 0x8c) = lbl_8047a9f8;
        }
        else
        {
            *(void **)(other + 0x8c) = lbl_8047a978;
        }
    }
}

} // extern "C"
