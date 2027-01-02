#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern void evtSetValue(u8 *evt, s32 expr, s32 val);

s32 func_80227c9c(u8 *evt, s32 isFirstCall);

s32 func_80227c9c(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *mario = marioGetPtr();
    s32 res = 0;

    (void)isFirstCall;
    if ((*(u32 *)(mario + 8) & 0x00800000U) == 0)
    {
        res = 1;
    }
    if (*(s32 *)(npc + 0x520) != 0)
    {
        res = 1;
    }
    evtSetValue(evt, args[0], res);
    return 2;
}

} // extern "C"
