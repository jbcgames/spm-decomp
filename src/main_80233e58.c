#include <common.h>

extern "C" {

extern u8 *npcGetWorkPtr(void);
extern s32 evtGetValue(u8 *evt, s32 expr);
extern void evtSetValue(u8 *evt, s32 expr, s32 val);

s32 func_80233e58(u8 *evt, s32 isFirstCall);

s32 func_80233e58(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *wp = npcGetWorkPtr();
    s32 mode = evtGetValue(evt, args[0]);
    s32 count = 0;
    s32 i;
    u8 *npc = *(u8 **)(wp + 8);

    (void)isFirstCall;
    for (i = 0; i < *(s32 *)(wp + 4); i++, npc += 0x748)
    {
        if (*(u32 *)(npc + 8) & 1U)
        {
            s32 type = *(s32 *)(npc + 0x49c);
            if (type == 0xea)
            {
                count++;
            }
            if (type == 0xeb)
            {
                count++;
            }
            if (type == 0xe8 && *(s32 *)(npc + 0x538) != 0)
            {
                count++;
            }
            if (type == 0xe9 && *(s32 *)(npc + 0x538) != 0)
            {
                count++;
            }
        }
    }

    if (mode != 0)
    {
        if (evtGetValue(evt, args[1]) == 0)
        {
            if (count >= 2)
            {
                return 0;
            }
        }
        else
        {
            if (count < 2)
            {
                return 0;
            }
        }
    }
    else
    {
        if (count >= 2)
        {
            evtSetValue(evt, args[1], 0);
        }
        else
        {
            evtSetValue(evt, args[1], 1);
        }
    }

    return 2;
}

} // extern "C"
