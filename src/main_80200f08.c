#include <common.h>

extern "C" {

extern u8 *npcIdToPtr(s32 id);

void func_80200f08(u8 *npc);

void func_80200f08(u8 *npc)
{
    if (*(s32 *)(npc + 0x530) != 0) {
        u8 *o = npcIdToPtr(*(s32 *)(npc + 0x530));
        if (o != NULL) {
            *(s32 *)(o + 0x52c) = 0;
        }
        *(s32 *)(npc + 0x530) = 0;
    }
}

} // extern "C"
