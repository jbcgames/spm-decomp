#include <common.h>

extern "C" {

extern u8 *npcGetPartById(u8 *npc, s32 id);
extern u8 *marioGetPtr(void);
extern void func_801cc150(u8 *npc, u8 *part, u8 *pos, s32 flags, s32 unk, s32 type);

void func_80222dc8(u8 *npc);

void func_80222dc8(u8 *npc)
{
    u8 *part = npcGetPartById(npc, 1);
    u8 *mario = marioGetPtr();
    s32 val;

    *(s32 *)(npc + 0x514) = 1;
    val = (*(u32 *)(mario + 0xc) & 1U) ? *(u16 *)(mario + 0x2e) : *(u16 *)(mario + 0x2c);
    if (val != 0x20)
    {
        func_801cc150(npc, part, part + 8, 0x4000, *(s32 *)(part + 0x378), 4);
    }
}

} // extern "C"
