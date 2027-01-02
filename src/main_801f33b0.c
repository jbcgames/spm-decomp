#include <common.h>

extern "C" {

extern u8 *func_801ca150(s32 id);
extern void func_801aaca4(u8 *npc);

s32 func_801f33b0(u8 *npc);

s32 func_801f33b0(u8 *npc)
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
    return 1;
}

} // extern "C"
