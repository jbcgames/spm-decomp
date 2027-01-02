#include <common.h>

extern "C" {

typedef struct NpcWork801e7d84 {
    u32 flags;
    s32 num;
    u8 *entries;
} NpcWork801e7d84;

extern NpcWork801e7d84 *npcGetWorkPtr(void);
extern void func_801aaca4(u8 *npc);

s32 func_801e7d84(u8 *evt, s32 isFirstCall);

s32 func_801e7d84(u8 *evt, s32 isFirstCall)
{
    NpcWork801e7d84 *wp = npcGetWorkPtr();
    u8 *npc = wp->entries;
    s32 i;

    (void)evt;
    (void)isFirstCall;
    for (i = 0; i < wp->num; i++, npc += 0x748)
    {
        u32 flags = *(u32 *)(npc + 8);
        if ((flags & 1U) &&
            *(s32 *)(npc + 0x2f8) != 6 &&
            *(s32 *)(npc + 0x2f8) != 7 &&
            (flags & 0x80000000U) == 0)
        {
            s32 type = *(s32 *)(npc + 0x49c);
            if (type == 0x120 || type == 0x123 || type == 0x126)
            {
                func_801aaca4(npc);
            }
        }
    }
    return 2;
}

} // extern "C"
