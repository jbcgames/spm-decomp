#include <common.h>

extern "C" {

extern void func_801cd3bc(u8 *npc, s32 a, s32 b);

void func_801fa8a4(u8 *npc, s32 a, s32 b);

void func_801fa8a4(u8 *npc, s32 a, s32 b)
{
    f32 ang;
    *(s32 *)(npc + 0x2f8) = 0xc;
    ang = (f32)(*(s32 *)(npc + 0x518) + 240000000) / 1024.0f;
    ang += 180.0f;
    if (ang >= 360.0f) {
        ang -= 360.0f;
    }
    *(s32 *)(npc + 0x518) = (s32)(1024.0f * ang) - 240000000;
    func_801cd3bc(npc, a, b);
}

} // extern "C"
