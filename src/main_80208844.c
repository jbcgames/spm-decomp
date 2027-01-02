#include <common.h>

extern "C" {

struct Vec3 { f32 x, y, z; };
extern void iconDispGx(struct Vec3 *pos, s32 a, s32 b, f32 c);

void func_80208844(s32 unused, u8 *npc);

void func_80208844(s32 unused, u8 *npc)
{
    struct Vec3 pos;
    (void)unused;
    pos.x = *(f32 *)(npc + 0x2a0);
    pos.y = *(f32 *)(npc + 0x2a4);
    pos.z = *(f32 *)(npc + 0x2a8);
    pos.y += 50.0f;
    iconDispGx(&pos, 0, 0x7c, 1.0f);
}

} // extern "C"
