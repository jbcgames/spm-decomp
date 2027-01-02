#include <common.h>

extern "C" {

extern f32 reviseAngle(f32 angle);

void func_80236880(u8 *npc);

void func_80236880(u8 *npc)
{
    if (*(s32 *)(npc + 0x2ec) == 0) {
        *(s32 *)(npc + 0x2ec) = 1;
        *(f32 *)(npc + 0x3c4) = 270.0f;
        *(f32 *)(npc + 0x3b4) = reviseAngle(*(f32 *)(npc + 0x3b4) - 90.0f);
    } else if (*(s32 *)(npc + 0x2ec) == 1) {
        *(s32 *)(npc + 0x2ec) = 0;
        *(f32 *)(npc + 0x3c4) = 0.0f;
        *(f32 *)(npc + 0x3b4) = reviseAngle(*(f32 *)(npc + 0x3b4) - 90.0f);
    }
}

} // extern "C"
