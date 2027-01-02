#include <common.h>

extern "C" {

extern s16 npcGetKillXp(u8 *npc);
extern u8 *marioGetPtr(void);
extern s32 npcHandleHitXp(u8 *mario, u8 *npc, s32 xp, s32 flags);
extern void pouchAddXp(s32 xp);

s32 func_80223e00(u8 *evt, s32 isFirstCall);

s32 func_80223e00(u8 *evt, s32 isFirstCall)
{
    s16 xp = npcGetKillXp(*(u8 **)(evt + 0x168));
    s32 res;

    (void)isFirstCall;
    res = npcHandleHitXp(marioGetPtr(), *(u8 **)(evt + 0x168), xp, 0);
    if (res != 0)
    {
        pouchAddXp(res);
    }
    return 2;
}

} // extern "C"
