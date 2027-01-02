#include <common.h>

extern "C" {

typedef struct Vec3_ {
    f32 x;
    f32 y;
    f32 z;
} Vec3_;

extern u8 *npcGetPartById(u8 *npc, s32 id);
extern void func_801b4fcc(u8 *part, Vec3_ *out);
extern void func_801cc150(u8 *npc, u8 *part, Vec3_ *pos, s32 flags, s32 unk, s32 type);

void func_801ef31c(u8 *npc);

void func_801ef31c(u8 *npc)
{
    u8 *part = npcGetPartById(npc, 1);
    Vec3_ pos;

    *(s32 *)(npc + 0x524) = 1;
    *(u32 *)(npc + 0x398) |= 1U;
    func_801b4fcc(part, &pos);
    func_801cc150(npc, part, &pos, 0, *(s32 *)(part + 0x378), 0);
}

} // extern "C"
