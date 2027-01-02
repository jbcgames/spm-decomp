#include <common.h>

extern "C" {

typedef struct Npc801fff0c {
    u8 pad[0x510];
    s32 work[10];
} Npc801fff0c;

extern s32 evtGetValue(u8 *evt, s32 expr);
extern void evtSetValue(u8 *evt, s32 expr, s32 val);
extern u8 *npcIdToPtr(s32 id);

s32 func_801fff0c(u8 *evt, s32 isFirstCall);

s32 func_801fff0c(u8 *evt, s32 isFirstCall)
{
    s32 count = 0;
    s32 *args = *(s32 **)(evt + 0x14);
    Npc801fff0c *npc = *(Npc801fff0c **)(evt + 0x168);
    s32 type = evtGetValue(evt, args[0]);
    s32 i;

    (void)isFirstCall;
    for (i = 0; i < 6; i++)
    {
        s32 id = npc->work[i + 3];
        if (id != 0)
        {
            u8 *other = npcIdToPtr(id);
            if (other == NULL)
            {
                npc->work[i + 3] = 0;
            }
            else if (*(s32 *)(other + 0x49c) != type)
            {
                npc->work[i + 3] = 0;
            }
            else
            {
                count++;
            }
        }
    }
    evtSetValue(evt, args[1], count);
    return 2;
}

} // extern "C"
