#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern u8 *npcIdToPtr(s32 id);
extern void evtSetValue(u8 *evt, s32 var, s32 val);

s32 func_80234000(u8 *evt, s32 isFirstCall);

s32 func_80234000(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 res;
    (void)isFirstCall;
    marioGetPtr();
    res = 0;
    if (*(f32 *)(npc + 0x45c) <= *(f32 *)(npc + 0x44c)) {
        res = (s32)npcIdToPtr(*(s32 *)(npc + 0x544));
    }
    evtSetValue(evt, args[0], res);
    return 2;
}

} // extern "C"
