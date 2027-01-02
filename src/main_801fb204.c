#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern u8 *npcIdToPtr(s32 id);
extern void evtSetValue(u8 *evt, s32 expr, s32 val);

s32 func_801fb204(u8 *evt, s32 isFirstCall);

s32 func_801fb204(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *mp = marioGetPtr();
    s32 res = 0;

    (void)isFirstCall;
    if ((*(u32 *)(mp + 8) & 0x800000U) == 0)
    {
        res = 1;
    }
    if (*(s32 *)(npc + 0x518) != 0)
    {
        res = 1;
    }
    if (npcIdToPtr(*(s32 *)(npc + 0x514)) != NULL)
    {
        res = 0;
    }
    evtSetValue(evt, args[0], res);
    return 2;
}

} // extern "C"
