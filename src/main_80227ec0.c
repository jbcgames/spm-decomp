#include <common.h>

extern "C" {

struct Vec3 { f32 x, y, z; };
extern void func_801ca3b8(u8 *p);

void func_80227ec0(u8 *npc);

void func_80227ec0(u8 *npc)
{
    struct Vec3 v = { 0 };
    *(struct Vec3 *)(npc + 0x9c) = v;
    func_801ca3b8(npc + 0x44);
}

} // extern "C"
