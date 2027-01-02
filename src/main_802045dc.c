#include <common.h>

extern "C" {

extern f32 reviseAngle(f32 angle);

s32 func_802045dc(u8 *evt, s32 isFirstCall);

s32 func_802045dc(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    f32 speed;
    (void)isFirstCall;
    *(f32 *)(npc + 0xd8) = 0.0f;
    *(f32 *)(npc + 0xdc) = 20.0f;
    *(f32 *)(npc + 0xe0) = 0.0f;
    if (*(s32 *)(npc + 0x51c) == -1) {
        speed = 120.0f;
    } else {
        speed = -120.0f;
    }
    if (*(s32 *)(npc + 0x2ec) == 0) {
        *(f32 *)(npc + 0xbc) = reviseAngle(*(f32 *)(npc + 0xbc) + speed * *(f32 *)(npc + 0x444));
    } else {
        *(f32 *)(npc + 0xb4) = reviseAngle(*(f32 *)(npc + 0xb4) + speed * *(f32 *)(npc + 0x444));
    }
    return 0;
}

} // extern "C"
