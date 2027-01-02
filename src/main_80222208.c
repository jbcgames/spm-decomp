#include <common.h>

extern "C" {

extern u8 *npcGetPartById(u8 *npc, s32 id);
extern u8 *marioGetPtr(void);
extern void func_801cc150(u8 *npc, u8 *part, u8 *pos, s32 flags, s32 unk, s32 type);

void func_80222208(u8 *npc);

void func_80222208(u8 *npc)
{
    u8 *part = npcGetPartById(npc, 1);
    s32 flags;

    marioGetPtr();
    flags = (*(s32 *)(npc + 0x520) == 1) ? 0x10000 : 0x2000;
    func_801cc150(npc, part, part + 8, flags, *(s32 *)(part + 0x378), 0);
}

} // extern "C"
