#include <common.h>

extern "C" {

extern u8 *npcGetPartById(u8 *npc, s32 id);
extern u8 *marioGetPtr(void);
extern void func_801cc150(u8 *npc, u8 *part, u8 *pos, s32 flags, s32 unk, s32 type);

void func_80233ba8(u8 *npc);

void func_80233ba8(u8 *npc)
{
    u8 *part = npcGetPartById(npc, 1);

    marioGetPtr();
    func_801cc150(npc, part, part + 8, 0x2000, *(s32 *)(part + 0x378), 0);
}

} // extern "C"
