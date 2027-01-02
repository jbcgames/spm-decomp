#include <common.h>

extern "C" {

extern u8 *npcGetPartById(u8 *npc, s32 partId);
extern void effSoftDelete(void *eff);
extern void evtDeleteID(s32 id);

s32 func_8020f244(u8 *evt, s32 isFirstCall);

s32 func_8020f244(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *p4 = npcGetPartById(npc, 4);
    u8 *p3 = npcGetPartById(npc, 3);

    (void)isFirstCall;
    if (*(void **)(p3 + 0x2b4) != NULL)
    {
        effSoftDelete(*(void **)(p3 + 0x2b4));
        *(void **)(p3 + 0x2b4) = NULL;
        evtDeleteID(*(s32 *)(p3 + 0x2b0));
        *(s32 *)(p3 + 0x2b0) = 0;
    }
    *(u32 *)(p4 + 0x2c) |= 6U;
    return 2;
}

} // extern "C"
