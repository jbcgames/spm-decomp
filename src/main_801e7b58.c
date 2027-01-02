#include <common.h>

extern "C" {

typedef struct Part801e7b58 {
    u8 pad[0x2a8];
    s32 work[16];
} Part801e7b58;

extern s32 evtGetValue(u8 *evt, s32 expr);
extern Part801e7b58 *npcGetPartById(u8 *npc, s32 partId);
extern void func_8012cd9c(void);

s32 func_801e7b58(u8 *evt, s32 isFirstCall);

s32 func_801e7b58(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 val = evtGetValue(evt, *(s32 *)(*(u8 **)(evt + 0x14)));
    Part801e7b58 *part = npcGetPartById(npc, 1);
    s32 i;

    (void)isFirstCall;
    for (i = 12; i < 14; i++)
    {
        if (part->work[i] == -1)
        {
            part->work[i] = val;
            func_8012cd9c();
            return 2;
        }
    }
    return 2;
}

} // extern "C"
