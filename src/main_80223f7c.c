#include <common.h>

extern "C" {

extern void func_801c0284(u8 *npc, s32 partId, s32 type, s32 *outA, u32 *outB);

s32 func_80223f7c(u8 *a0, u8 *part, s32 a2, s32 type, s32 dmg, u32 flags);

s32 func_80223f7c(u8 *a0, u8 *part, s32 a2, s32 type, s32 dmg, u32 flags)
{
    u8 *npc = *(u8 **)(part + 0x388);
    s32 outA;
    u32 outB;

    (void)a0;
    (void)a2;
    func_801c0284(npc, *(u16 *)part, type, &outA, &outB);

    if (*(s32 *)(npc + 0x720) != 0 && type == 0x11)
    {
        return 4;
    }
    if (*(s32 *)(npc + 0x2f8) == 4)
    {
        return 4;
    }
    if (flags & 0x3e0U)
    {
        return 4;
    }
    if (outB & 1U)
    {
        *(s32 *)(npc + 0x14) = 0;
        return *(s32 *)(npc + 0x2f8) == 1;
    }
    if (dmg - outA <= 0 && (type == 2 || type == 4))
    {
        *(s32 *)(npc + 0x14) = 0;
        return 1;
    }
    return 4;
}

} // extern "C"
