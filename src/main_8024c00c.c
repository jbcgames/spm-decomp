#include <common.h>

extern "C" {

typedef void (*NpcCb8024c00c)(u8 *npc, u8 *part);

extern u8 *npcGetPartById(u8 *npc, s32 partId);
extern void func_801b4fcc(u8 *part, f32 *pos);
extern void func_801cc150(u8 *npc, u8 *part, f32 *pos, s32 a, u32 b, s32 c);
extern NpcCb8024c00c func_801c360c(u8 *npc, s32 idx);

void func_8024c00c(u8 *npc);

void func_8024c00c(u8 *npc)
{
    f32 pos[3];
    u8 *part = npcGetPartById(npc, 1);
    NpcCb8024c00c cb;

    *(u32 *)(npc + 0x10) &= ~3U;
    *(u32 *)(npc + 0x398) |= 1U;
    *(s32 *)(npc + 0x518) = 1;
    func_801b4fcc(part, pos);
    func_801cc150(npc, part, pos, 0, *(u32 *)(part + 0x378), 4);
    cb = func_801c360c(npc, 0xc);
    if (cb != NULL)
    {
        cb(npc, part);
    }
}

} // extern "C"
