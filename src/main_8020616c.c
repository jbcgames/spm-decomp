#include <common.h>

extern "C" {

extern void func_801c8d54(u8 *npc);
extern f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern f32 reviseAngle(f32 angle);

s32 func_8020616c(u8 *evt, s32 isFirstCall);

s32 func_8020616c(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    (void)isFirstCall;
    *(s32 *)(npc + 0x298) = 7;
    func_801c8d54(npc);
    *(u32 *)(npc + 8) |= 0x0c00000cU;
    *(f32 *)(npc + 0x4b8) = 180.0f;
    *(f32 *)(npc + 0x3b4) = reviseAngle(angleABf(0.0f, 0.0f, 1.0f, 0.0f));
    *(f32 *)(npc + 0x3b8) = 650.0f;
    *(f32 *)(npc + 0x3bc) = 850.0f;
    return 2;
}

} // extern "C"
