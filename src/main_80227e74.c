#include <common.h>

extern "C" {

struct Vec3 { f32 x, y, z; };
extern u8 *npcGetPartById(u8 *npc, s32 id);

void func_80227e74(u8 *npc);

void func_80227e74(u8 *npc)
{
    u8 *part = npcGetPartById(npc, 2);
    struct Vec3 v = { 0 };
    *(struct Vec3 *)(part + 0xac) = v;
}

} // extern "C"
