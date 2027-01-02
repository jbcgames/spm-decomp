#include <common.h>

extern "C" {

typedef void (*NpcCb80233444)(u8 *npc, u8 *part);

extern u8 *npcGetPartById(u8 *npc, s32 partId);
extern void func_801b4fcc(u8 *part, f32 *pos);
extern void func_801cc150(u8 *npc, u8 *part, f32 *pos, s32 a, u32 b, s32 c);
extern NpcCb80233444 func_801c360c(u8 *npc, s32 idx);

void func_80233444(u8 *npc);

void func_80233444(u8 *npc)
{
    f32 pos[3];
    u8 *part = npcGetPartById(npc, 1);
    NpcCb80233444 cb;

    if (*(s32 *)(npc + 0x2f8) == 1 && *(s32 *)(npc + 0x38c) == 1)
    {
        *(u32 *)(npc + 8) &= ~0x800U;
        *(u32 *)(npc + 0x398) |= 0x20000U;
        *(s32 *)(npc + 0x51c) = 1;
    }
    func_801b4fcc(part, pos);
    func_801cc150(npc, part, pos, 0, *(u32 *)(part + 0x378), 0);
    cb = func_801c360c(npc, 0xc);
    if (cb != NULL)
    {
        cb(npc, part);
    }
}

} // extern "C"
