#include <common.h>

extern "C" {

extern u8 *npcGetPartById(u8 *npc, s32 partId);

s32 func_801f4540(u8 *a, u8 *part, s32 type);

s32 func_801f4540(u8 *a, u8 *part, s32 type)
{
    u8 *p2 = npcGetPartById(*(u8 **)(part + 0x388), 2);

    (void)a;
    if (*(s32 *)(p2 + 0x2bc) != 0)
    {
        if (*(u16 *)part != 2)
        {
            return 4;
        }
        switch (type)
        {
            case 6:
            case 0x25:
                return 4;
            default:
                *(s32 *)(part + 0x2a8) = 1;
                (*(s32 *)(part + 0x2b4))++;
                return 1;
        }
    }
    return 4;
}

} // extern "C"
