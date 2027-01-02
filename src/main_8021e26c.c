#include <common.h>

extern "C" {

extern s32 irand(s32 max);
extern f32 reviseAngle(f32 angle);

s32 func_8021e26c(u8 *evt, s32 isFirstCall);

s32 func_8021e26c(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    f32 ang = (f32)*(s32 *)(npc + 0x538);
    (void)isFirstCall;
    if (*(s32 *)(npc + 0x2ec) != 0) {
        ang += (f32)irand(180);
        ang = reviseAngle(ang);
    }
    *(s32 *)(npc + 0x538) = (s32)ang;
    return 2;
}

} // extern "C"
