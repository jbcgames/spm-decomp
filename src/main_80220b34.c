#include <common.h>

extern "C" {

extern f32 reviseAngle(f32 a);

s32 func_80220b34(u8 *evt, s32 isFirstCall);

s32 func_80220b34(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    if (isFirstCall != 0) {
        *(f32 *)(npc + 0xb8) = 0.0f;
    }
    *(f32 *)(npc + 0xb8) = reviseAngle(*(f32 *)(npc + 0xb8) + 2160.0f * *(f32 *)(npc + 0x444));
    return 0;
}

} // extern "C"
