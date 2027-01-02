#include <common.h>

extern "C" {

extern u8 *func_801ca150(s32 id);
extern void func_801aaca4(u8 *npc);

void func_801f3354(u8 *npc);

void func_801f3354(u8 *npc)
{
    if (*(s32 *)(npc + 0x52c) != 0)
    {
        u8 *other = func_801ca150(*(s32 *)(npc + 0x52c));
        if (other != NULL && *(s32 *)(other + 0x510) == 0)
        {
            func_801aaca4(other);
            *(s32 *)(npc + 0x52c) = 0;
        }
    }
}

} // extern "C"
