#include <common.h>

extern "C" {

extern void evtSetValue(u8 *evt, s32 expr, s32 val);

static inline s32 check_sub(u8 *p)
{
    if (p == NULL)
    {
        return 0;
    }
    if ((*(u32 *)(p + 8) & 1U) == 0)
    {
        return 0;
    }
    if (*(u32 *)(p + 8) & 0x80000000U)
    {
        return 0;
    }
    return *(s32 *)(p + 0x49c) == 0xb0;
}

s32 func_80223e60(u8 *evt, s32 isFirstCall);

s32 func_80223e60(u8 *evt, s32 isFirstCall)
{
    s32 count = 0;
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 *args = *(s32 **)(evt + 0x14);
    s32 i;

    (void)isFirstCall;
    for (i = 0; i < 10; i++)
    {
        if (check_sub(*(u8 **)(npc + (i + 4) * 4 + 0x510)))
        {
            count++;
        }
        else
        {
            *(u8 **)(npc + (i + 4) * 4 + 0x510) = NULL;
        }
    }

    evtSetValue(evt, args[0], count);
    return 2;
}

} // extern "C"
