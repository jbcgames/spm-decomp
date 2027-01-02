#include <common.h>

extern "C" {

extern u8 *npcIdToPtr(s32 id);
extern void evtSetValue(u8 *evt, s32 expr, s32 val);

s32 func_801d39c4(u8 *evt, s32 isFirstCall);

s32 func_801d39c4(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 result = 0;
    u8 *other;

    (void)isFirstCall;
    other = npcIdToPtr(*(s32 *)(npc + 0x51c));
    if (other != NULL && *(s32 *)(other + 0x514) != 0)
    {
        result = 1;
    }
    other = npcIdToPtr(*(s32 *)(npc + 0x520));
    if (other != NULL && *(s32 *)(other + 0x514) != 0)
    {
        result = 1;
    }
    other = npcIdToPtr(*(s32 *)(npc + 0x524));
    if (other != NULL && *(s32 *)(other + 0x514) != 0)
    {
        result = 1;
    }
    evtSetValue(evt, args[0], result);
    return 2;
}

} // extern "C"
