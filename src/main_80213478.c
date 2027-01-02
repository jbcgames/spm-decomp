#include <common.h>

extern "C" {

extern u8 *lbl_805aea08;
extern u8 *npcIdToPtr(s32 id);

s32 func_80213478(u8 *evt, s32 isFirstCall);

s32 func_80213478(u8 *evt, s32 isFirstCall)
{
    s32 i;

    (void)evt;
    (void)isFirstCall;
    for (i = 0; i < 8; i++)
    {
        s32 id = *(s32 *)(lbl_805aea08 + i * 0x24 + 4);
        if (id != 0)
        {
            u8 *npc = npcIdToPtr(id);
            if (npc != NULL)
            {
                *(s32 *)(lbl_805aea08 + i * 0x24 + 4) = 0;
                *(s32 *)(npc + 0x510) = -1;
                if (*(s32 *)(npc + 0x518) == 0)
                {
                    *(s32 *)(npc + 0x518) = 1;
                    *(u32 *)(npc + 0x398) |= 1U;
                }
            }
        }
    }
    return 2;
}

} // extern "C"
