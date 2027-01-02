#include <common.h>

extern "C" {

extern void func_801c0284(u8 *npc, u16 partId, s32 d, s32 *out1, s32 *out2);

s32 func_802244dc(s32 a, u8 *part, s32 c, s32 d, s32 e);

s32 func_802244dc(s32 a, u8 *part, s32 c, s32 d, s32 e)
{
    u8 *npc = *(u8 **)(part + 0x388);
    s32 out1;
    s32 out2;

    (void)a;
    (void)c;
    func_801c0284(npc, *(u16 *)(part + 0), d, &out1, &out2);
    if (e - out1 <= 0 && d == 2 && *(s32 *)(npc + 0x2f8) == 1)
    {
        return 1;
    }
    return 4;
}

} // extern "C"
