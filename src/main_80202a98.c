#include <common.h>

extern "C" {

extern u8 *npcGetWorkPtr(void);
extern void func_801bcc00(u8 *npc, s32 param);

s32 func_80202a98(u8 *evt, s32 isFirstCall);

s32 func_80202a98(u8 *evt, s32 isFirstCall)
{
    u8 *wp = npcGetWorkPtr();
    u8 *npc = *(u8 **)(wp + 8);
    s32 i;

    (void)evt;
    (void)isFirstCall;
    for (i = 0; i < *(s32 *)(wp + 4); i++, npc += 0x748)
    {
        if ((*(u32 *)(npc + 8) & 1U) && (*(u32 *)(npc + 8) & 0x80000000U) == 0 && *(s32 *)(npc + 0x49c) == 0xb1)
        {
            switch (*(s32 *)(npc + 0x2f8))
            {
                case 1:
                case 2:
                case 4:
                case 5:
                case 11:
                case 12:
                case 13:
                    *(u32 *)(npc + 0x10) |= 0x01000000U;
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
