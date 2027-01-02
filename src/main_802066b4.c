#include <common.h>

extern "C" {

typedef struct Part802066b4 {
    u8 pad[0x2a8];
    s32 ids[10];
} Part802066b4;

extern Part802066b4 *npcGetPartById(u8 *npc, s32 partId);
extern u8 *npcIdToPtr(s32 id);
extern void evtSetValue(u8 *evt, s32 expr, s32 val);

s32 func_802066b4(u8 *evt, s32 isFirstCall);

s32 func_802066b4(u8 *evt, s32 isFirstCall)
{
    s32 outVar = *(s32 *)(*(u8 **)(evt + 0x14));
    s32 count = 0;
    Part802066b4 *part = npcGetPartById(*(u8 **)(evt + 0x168), 1);
    s32 i;

    (void)isFirstCall;
    for (i = 0; i < 10; i++)
    {
        if (part->ids[i] != 0)
        {
            if (npcIdToPtr(part->ids[i]) == NULL)
            {
                part->ids[i] = 0;
            }
            else
            {
                count++;
            }
        }
    }
    evtSetValue(evt, outVar, count);
    return 2;
}

} // extern "C"
