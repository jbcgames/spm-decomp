#include <common.h>

extern "C" {

typedef struct Work805aea10 {
    u8 pad[0x648];
    struct {
        s32 state;
        u8 pad2[0x2c];
    } items[18];
} Work805aea10;

extern s32 evtGetValue(u8 *evt, s32 expr);
extern u8 *npcGetPartById(u8 *npc, s32 id);
extern Work805aea10 *lbl_805aea10;

s32 func_80229e84(u8 *evt, s32 isFirstCall);

s32 func_80229e84(u8 *evt, s32 isFirstCall)
{
    Work805aea10 *wp;
    s32 val = evtGetValue(evt, *(s32 *)(*(u8 **)(evt + 0x14)));
    wp = lbl_805aea10;
    s32 i;

    (void)isFirstCall;
    npcGetPartById(*(u8 **)(evt + 0x168), 2);
    if (val != 0)
    {
        for (i = 0; i < 18; i++)
        {
            wp->items[i].state = 3;
        }
    }
    else
    {
        for (i = 0; i < 18; i++)
        {
            wp->items[i].state = 9;
        }
    }
    return 2;
}

} // extern "C"
