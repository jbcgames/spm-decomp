#include <common.h>

extern "C" {

extern s32 func_801d2208(u8 *npc, s32 *a, s32 *b);
extern s32 func_801d25b8(u8 *npc);

s32 func_802342f8(u8 *npc, s32 flag);

s32 func_802342f8(u8 *npc, s32 flag)
{
    s32 a = 0;
    s32 b = 0;

    if (flag == 0)
    {
        if (!func_801d2208(npc, &a, &b))
        {
            return 0;
        }
        return *(s32 *)(npc + 0x40c) != 0;
    }
    return func_801d25b8(npc);
}

} // extern "C"
