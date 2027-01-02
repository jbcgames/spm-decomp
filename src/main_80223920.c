#include <common.h>

extern "C" {

typedef struct NpcWork80223920 {
    u32 flags;
    u32 num;
    u8 *entries;
} NpcWork80223920;

extern NpcWork80223920 *npcGetWorkPtr(void);

s32 func_80223920(u8 *evt, s32 isFirstCall);

s32 func_80223920(u8 *evt, s32 isFirstCall)
{
    NpcWork80223920 *wp = npcGetWorkPtr();
    u32 i;

    (void)isFirstCall;
    for (i = 0; i < wp->num; i++)
    {
        u8 *npc = wp->entries + i * 0x748;
        u32 flags = *(u32 *)(npc + 8);
        if ((flags & 1U) &&
            *(s32 *)(npc + 0x2f8) == 1 &&
            *(s32 *)(npc + 0x38c) != 1 &&
            (flags & 0x80000000U) == 0 &&
            npc != *(u8 **)(evt + 0x168))
        {
            s32 type = *(s32 *)(npc + 0x49c);
            if (type == 0xad || type == 0xae || type == 0xaf)
            {
                *(u32 *)(npc + 0x398) |= 0x10000U;
            }
        }
    }
    return 2;
}

} // extern "C"
