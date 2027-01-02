#include <common.h>

extern "C" {

extern u8 *npcGetPartById(u8 *npc, s32 id);
extern u8 *marioGetPtr(void);
extern s32 func_801be14c(u8 *mario, u8 *npc);
extern u8 *func_801c2480(u8 *npc, s32 id);
extern s32 func_801e4488(u8 *npc, s32 b, u8 *part, s32 zero);

s32 func_80230b7c(u8 *npc, s32 b);

s32 func_80230b7c(u8 *npc, s32 b)
{
    npcGetPartById(npc, 1);
    if (*(s32 *)(npc + 0x52c) != 0)
    {
        return 1;
    }
    return func_801e4488(npc, b, func_801c2480(npc, func_801be14c(marioGetPtr(), npc)), 0);
}

} // extern "C"
