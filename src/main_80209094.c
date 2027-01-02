#include <common.h>

extern "C" {

extern u8 lbl_804977a0[];
extern u8 lbl_80497610[];
extern u8 *npcGetPartById(u8 *npc, s32 partId);
extern void func_801c01a8(u8 *part, s32 a, s32 b);

void func_80209094(u8 *npc);

void func_80209094(u8 *npc)
{
    u8 *part = npcGetPartById(npc, 5);

    if (*(s32 *)(npc + 0x508) > 0)
    {
        if (*(u8 **)(part + 0x9c) != lbl_804977a0)
        {
            *(u8 **)(part + 0x9c) = lbl_804977a0;
            func_801c01a8(part, *(s32 *)(part + 0x11c), 1);
        }
    }
    else
    {
        if (*(u8 **)(part + 0x9c) != lbl_80497610)
        {
            *(u8 **)(part + 0x9c) = lbl_80497610;
            func_801c01a8(part, *(s32 *)(part + 0x11c), 1);
        }
    }
}

} // extern "C"
