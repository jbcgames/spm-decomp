#include <common.h>

extern "C" {

typedef struct Npc801d97b0 {
    u8 pad0[0x518];
    s32 ids[7];
    s32 count;
} Npc801d97b0;

extern u8 *npcIdToPtr(s32 id);
extern void evtSetValue(u8 *evt, s32 expr, s32 val);

s32 func_801d97b0(u8 *evt, s32 isFirstCall);

s32 func_801d97b0(u8 *evt, s32 isFirstCall)
{
    Npc801d97b0 *npc = *(Npc801d97b0 **)(evt + 0x168);
    s32 *args = *(s32 **)(evt + 0x14);
    s32 found = 0;
    s32 i;

    (void)isFirstCall;
    for (i = 0; i < npc->count; i++)
    {
        if (npcIdToPtr(npc->ids[i]) != NULL)
        {
            found = 1;
            break;
        }
    }
    evtSetValue(evt, args[0], found);
    return 2;
}

} // extern "C"
