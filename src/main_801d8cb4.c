#include <common.h>

extern "C" {

extern s32 marioCheck3d(void);
extern f32 reviseAngle(f32 a);

s32 func_801d8cb4(u8 *evt, s32 isFirstCall);

s32 func_801d8cb4(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    (void)isFirstCall;
    *(f32 *)(npc + 0x528) = 90.0f;
    if (*(s32 *)(npc + 0x508) > 0) {
        *(f32 *)(npc + 0x52c) = 90.0f;
    } else {
        *(f32 *)(npc + 0x52c) = 180.0f;
    }
    if (marioCheck3d() == 0) {
        if (*(f32 *)(npc + 0x52c) < 180.0f) {
            *(f32 *)(npc + 0x52c) = 110.0f;
        } else {
            *(f32 *)(npc + 0x52c) = 250.0f;
        }
    }
    *(f32 *)(npc + 0x530) = *(f32 *)(npc + 0x528);
    *(f32 *)(npc + 0x534) = *(f32 *)(npc + 0x52c);
    *(f32 *)(npc + 0x538) = reviseAngle(180.0f + *(f32 *)(npc + 0x530));
    *(f32 *)(npc + 0x53c) = reviseAngle(180.0f + *(f32 *)(npc + 0x534));
    *(f32 *)(npc + 0x2bc) = *(f32 *)(npc + 0x2a0) + 1.0f;
    *(f32 *)(npc + 0x2c0) = *(f32 *)(npc + 0x2a4);
    *(f32 *)(npc + 0x2c4) = *(f32 *)(npc + 0x2a8);
    *(f32 *)(npc + 0x518) = 0.0f;
    *(f32 *)(npc + 0x514) = 0.0f;
    return 2;
}

} // extern "C"
