#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern f32 reviseAngle(f32 angle);

s32 func_80203578(u8 *evt, s32 isFirstCall);

s32 func_80203578(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    f32 speed;
    (void)isFirstCall;
    marioGetPtr();
    speed = (f32)(*(s32 *)(npc + 0x508) * 0x528);
    if (*(s32 *)(npc + 0x2ec) == 0) {
        *(f32 *)(npc + 0xbc) = reviseAngle(*(f32 *)(npc + 0xbc) + speed * *(f32 *)(npc + 0x444));
    } else {
        *(f32 *)(npc + 0xb4) = reviseAngle(*(f32 *)(npc + 0xb4) + speed * *(f32 *)(npc + 0x444));
    }
    return 0;
}

} // extern "C"
