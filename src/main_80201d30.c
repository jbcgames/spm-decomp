#include <common.h>

extern "C" {

typedef struct NpcWork80201d30 {
    u32 flags;
    s32 num;
    u8 *entries;
} NpcWork80201d30;

extern NpcWork80201d30 *npcGetWorkPtr(void);
extern void evtSetValue(u8 *evt, s32 expr, s32 val);

s32 func_80201d30(u8 *evt, s32 isFirstCall);

s32 func_80201d30(u8 *evt, s32 isFirstCall)
{
    s32 outVar = *(s32 *)(*(u8 **)(evt + 0x14));
    s32 count = 0;
    NpcWork80201d30 *wp = npcGetWorkPtr();
    u8 *npc = wp->entries;
    s32 i;
    s32 res;

    (void)isFirstCall;
    for (i = 0; i < wp->num; i++, npc += 0x748)
    {
        if ((*(u32 *)(npc + 8) & 1U) && *(s32 *)(npc + 0x49c) == 0xb1)
        {
            count++;
        }
    }
    if (count < 6)
    {
        res = 6 - count;
        if (res > 3)
        {
            res = 3;
        }
    }
    else
    {
        res = 0;
    }
    evtSetValue(evt, outVar, res);
    return 2;
}

} // extern "C"
