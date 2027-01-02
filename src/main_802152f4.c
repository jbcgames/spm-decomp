#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 expr);
extern u8 *evtNpcNameToPtr(u8 *evt, s32 name);
extern u8 *npcGetPartById(u8 *npc, s32 partId);

s32 func_802152f4(u8 *evt, s32 isFirstCall);

s32 func_802152f4(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    s32 name = evtGetValue(evt, args[0]);
    s32 partId = evtGetValue(evt, args[1]);
    s32 val = evtGetValue(evt, args[2]);
    u8 *target = NULL;
    u8 *npc = evtNpcNameToPtr(evt, name);

    (void)isFirstCall;
    if (npc == NULL)
    {
        return 2;
    }
    if (partId != 0)
    {
        u8 *part = npcGetPartById(npc, partId);
        if (part != NULL)
        {
            target = part + 0x54;
        }
    }
    else
    {
        target = npc + 0x44;
    }
    if (target != NULL)
    {
        *(s32 *)(target + 0x250) = val;
    }
    return 2;
}

} // extern "C"
