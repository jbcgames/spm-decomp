#include <common.h>

extern "C" {

extern f32 compAngle(f32 a, f32 b);
extern f32 reviseAngle(f32 a);

s32 func_801d2638(u8 *evt, s32 isFirstCall);

s32 func_801d2638(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    f32 diff;
    (void)isFirstCall;
    if (*(s32 *)(evt + 0x98) == 0) {
        *(f32 *)(evt + 0x9c) = *(f32 *)(npc + 0x530);
        *(s32 *)(evt + 0x98) = 1;
    }
    *(f32 *)(npc + 0xdc) = 25.0f;
    diff = compAngle(*(f32 *)(npc + 0x530), *(f32 *)(evt + 0x9c));
    if (diff > 0.0f) {
        *(f32 *)(evt + 0x9c) -= 5.0f;
        if (compAngle(*(f32 *)(npc + 0x530), *(f32 *)(evt + 0x9c)) < 0.0f) {
            *(f32 *)(evt + 0x9c) = *(f32 *)(npc + 0x530);
        }
    } else if (diff < 0.0f) {
        *(f32 *)(evt + 0x9c) += 5.0f;
        if (compAngle(*(f32 *)(npc + 0x530), *(f32 *)(evt + 0x9c)) >= 0.0f) {
            *(f32 *)(evt + 0x9c) = *(f32 *)(npc + 0x530);
        }
    }
    if (*(s32 *)(npc + 0x2ec) == 0) {
        *(f32 *)(npc + 0xbc) = reviseAngle(180.0f + *(f32 *)(evt + 0x9c));
    } else {
        *(f32 *)(npc + 0xb4) = reviseAngle(180.0f + *(f32 *)(evt + 0x9c));
    }
    return 2;
}

} // extern "C"
