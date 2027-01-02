#include <common.h>

extern "C" {

struct Vec3 { f32 x, y, z; };
extern struct Vec3 lbl_80343d18;
extern u8 *npcGetPartById(u8 *npc, s32 id);

void func_8023626c(u8 *npc);

void func_8023626c(u8 *npc)
{
    u8 *part;
    f32 x = lbl_80343d18.x;
    f32 y = lbl_80343d18.y;
    f32 z = lbl_80343d18.z;
    *(f32 *)(npc + 0xe4) = x;
    *(f32 *)(npc + 0xe8) = y;
    *(f32 *)(npc + 0xec) = z;
    part = npcGetPartById(npc, 1);
    x = lbl_80343d18.x;
    y = lbl_80343d18.y;
    z = lbl_80343d18.z;
    *(f32 *)(part + 0xf4) = x;
    *(f32 *)(part + 0xf8) = y;
    *(f32 *)(part + 0xfc) = z;
}

} // extern "C"
