#include <common.h>

extern "C" {

extern s32 lbl_8033f2f0[2];
extern void evtSetValue(u8 *evt, s32 expr, s32 val);

static inline s32 check_npc_alive(u8 *p)
{
    if ((*(u32 *)(p + 8) & 1U) == 0)
    {
        return 0;
    }
    if (*(u32 *)(p + 8) & 0x80000000U)
    {
        return 0;
    }
    if (*(s32 *)(p + 0x2f8) == 4)
    {
        return 0;
    }
    if (*(s32 *)(p + 0x2f8) == 5)
    {
        return 0;
    }
    if (*(s32 *)(p + 0x2f8) == 12)
    {
        return 0;
    }
    return 1;
}

s32 func_801f9a00(u8 *evt, s32 isFirstCall);

s32 func_801f9a00(u8 *evt, s32 isFirstCall)
{
    s32 idx[2];
    s32 count = 0;
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 *args = *(s32 **)(evt + 0x14);
    s32 i;

    (void)isFirstCall;
    idx[0] = lbl_8033f2f0[0];
    idx[1] = lbl_8033f2f0[1];
    for (i = 0; i < 2; i++)
    {
        u8 *sub = *(u8 **)(npc + idx[i] * 4 + 0x510);
        if (sub != NULL && check_npc_alive(sub))
        {
            count++;
        }
    }

    evtSetValue(evt, args[0], count);
    return 2;
}

} // extern "C"
