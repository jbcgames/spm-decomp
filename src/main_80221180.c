#include <common.h>

extern "C" {

extern void func_80221308(u8 *npc, s32 idx);

s32 func_80221180(u8 *evt, s32 isFirstCall);

s32 func_80221180(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);

    (void)isFirstCall;
    *(s32 *)(npc + 0x4f0) = 1;
    switch (*(s32 *)(npc + 0x510))
    {
        case 3:
            switch (*(s32 *)(npc + 0x4f8))
            {
                case 3:
                    func_80221308(npc, 3);
                    *(s32 *)(npc + 0x510) = 2;
                    break;
                case 2:
                    func_80221308(npc, 3);
                    func_80221308(npc, 2);
                    *(s32 *)(npc + 0x510) = 1;
                    break;
                case 1:
                    func_80221308(npc, 3);
                    func_80221308(npc, 2);
                    func_80221308(npc, 1);
                    *(s32 *)(npc + 0x510) = 0;
                    *(u32 *)(npc + 8) |= 0x80000000U;
                    break;
            }
            break;
        case 2:
            switch (*(s32 *)(npc + 0x4f8))
            {
                case 2:
                    func_80221308(npc, 2);
                    *(s32 *)(npc + 0x510) = 1;
                    break;
                case 1:
                    func_80221308(npc, 2);
                    func_80221308(npc, 1);
                    *(s32 *)(npc + 0x510) = 0;
                    *(u32 *)(npc + 8) |= 0x80000000U;
                    break;
            }
            break;
        case 1:
            switch (*(s32 *)(npc + 0x4f8))
            {
                case 1:
                    func_80221308(npc, 1);
                    *(s32 *)(npc + 0x510) = 0;
                    *(u32 *)(npc + 8) |= 0x80000000U;
                    break;
            }
            break;
    }
    return 2;
}

} // extern "C"
