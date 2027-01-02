#include <common.h>

extern "C" {

extern u8 *npcGetWorkPtr(void);
extern void func_801bcc00(u8 *npc, s32 param);
extern s32 irand(s32 max);

s32 func_8023192c(u8 *evt, s32 isFirstCall);

s32 func_8023192c(u8 *evt, s32 isFirstCall)
{
    u8 *wp = npcGetWorkPtr();
    u8 *npc = *(u8 **)(wp + 8);
    s32 i;

    (void)evt;
    (void)isFirstCall;
    for (i = 0; i < *(s32 *)(wp + 4); i++, npc += 0x748)
    {
        if ((*(u32 *)(npc + 8) & 1U) && (*(u32 *)(npc + 8) & 0x80000000U) == 0 && *(s32 *)(npc + 0x49c) == 0x149)
        {
            switch (*(s32 *)(npc + 0x2f8))
            {
                case 1:
                    if (*(s32 *)(npc + 0x518) == 1)
                    {
                        func_801bcc00(npc, 0);
                    }
                    else
                    {
                        *(s32 *)(npc + 0x520) = irand(500) + 20;
                        *(s32 *)(npc + 0x518) = 3;
                        *(u32 *)(npc + 0x398) |= 1U;
                    }
                    break;
                case 2:
                case 4:
                case 5:
                case 11:
                case 12:
                case 13:
                    func_801bcc00(npc, 0);
                    break;
                case 3:
                    break;
            }
        }
    }

    return 2;
}

} // extern "C"
