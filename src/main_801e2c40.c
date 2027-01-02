#include <common.h>

extern "C" {

extern u8 lbl_80438ac8[];
extern u8 *npcGetPartById(u8 *npc, s32 id);
extern void func_801e4488(u8 *npc, s32 type, u8 *part, s32 zero);

void func_801e2c40(u8 *npc, s32 type);

void func_801e2c40(u8 *npc, s32 type)
{
    func_801e4488(npc, type, npcGetPartById(npc, 1), 0);
    switch (type)
    {
        case 1:
        case 2:
            *(u32 *)(npc + 8) |= 8U;
            *(void **)(npc + 0x360) = lbl_80438ac8;
            break;
    }
}

} // extern "C"
