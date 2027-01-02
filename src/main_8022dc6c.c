#include <common.h>

extern "C" {

struct Vec3 { f32 x, y, z; };
extern void func_801b4fcc(u8 *part, struct Vec3 *pos);
extern void func_801cc150(u8 *npc, u8 *part, struct Vec3 *pos, s32 a, s32 b, s32 c);

void func_8022dc6c(u8 *npc, u8 *part);

void func_8022dc6c(u8 *npc, u8 *part)
{
    struct Vec3 pos;
    func_801b4fcc(part, &pos);
    func_801cc150(npc, part, &pos, 0x10000, *(s32 *)(part + 0x378), 0);
    if (*(s32 *)(npc + 0x2f8) == 2 && *(s32 *)(npc + 0x620) == 0x2d && *(s32 *)(npc + 0x4f0) > 0) {
        *(f32 *)(npc + 0x624) = 0.001f;
        *(u32 *)(npc + 0x398) |= 1U;
    }
}

} // extern "C"
