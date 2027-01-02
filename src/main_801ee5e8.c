#include <common.h>

extern "C" {

typedef struct NpcWork801ee5e8 {
    u32 flags;
    s32 num;
    u8 *entries;
} NpcWork801ee5e8;

extern NpcWork801ee5e8 *npcGetWorkPtr(void);
extern void evtSetValue(u8 *evt, s32 expr, s32 val);

s32 func_801ee5e8(u8 *evt, s32 isFirstCall);

s32 func_801ee5e8(u8 *evt, s32 isFirstCall)
{
    s32 outVar = *(s32 *)(*(u8 **)(evt + 0x14));
    NpcWork801ee5e8 *wp = npcGetWorkPtr();
    s32 count = 0;
    u8 *npc = wp->entries;
    s32 i;

    (void)isFirstCall;
    for (i = 0; i < wp->num; i++, npc += 0x748)
    {
        u32 flags = *(u32 *)(npc + 8);
        if ((flags & 1U) && (flags & 0x80000000U) == 0 && *(s32 *)(npc + 0x49c) == 0x138)
        {
            if (*(s32 *)(npc + 0x2f8) == 1)
            {
                count++;
            }
        }
    }
    evtSetValue(evt, outVar, count);
    return 2;
}

} // extern "C"
