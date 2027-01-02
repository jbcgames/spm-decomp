#include <common.h>

extern "C" {

extern u8 *npcIdToPtr(s32 id);
extern f32 reviseAngle(f32 angle);
extern void func_801cd3bc(u8 *npc, s32 a, s32 b);

void func_801fb69c(u8 *npc, s32 a, s32 b);

void func_801fb69c(u8 *npc, s32 a, s32 b)
{
    u8 *other = npcIdToPtr(*(s32 *)(npc + 0x514));
    *(s32 *)(npc + 0x528) = 1;
    *(f32 *)(npc + 0x3b4) = reviseAngle(180.0f + *(f32 *)(npc + 0x3b4));
    *(s32 *)(npc + 0x2f8) = 0xc;
    if (other != NULL) {
        *(s32 *)(other + 0x524) = 1;
    }
    func_801cd3bc(npc, a, b);
}

} // extern "C"
