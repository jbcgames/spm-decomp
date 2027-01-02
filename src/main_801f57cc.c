#include <common.h>

extern "C" {

extern s32 irand(s32 n);
extern void func_801e46a4(void);

s32 func_801f57cc(u8 *evt, s32 isFirstCall);

s32 func_801f57cc(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *sub = *(u8 **)(npc + 0x510);
    f32 x, y, z;
    (void)isFirstCall;
    *(f32 *)(sub + 0x700) = (f32)irand(0x167);
    *(f32 *)(sub + 0x704) = (f32)irand(0x167);
    *(f32 *)(sub + 0x708) = 40.0f;
    *(f32 *)(sub + 0x70c) = 0.0f;
    *(f32 *)(npc + 0x45c) = 0.0f;
    *(f32 *)(npc + 0x44c) = 0.0f;
    x = *(f32 *)(npc + 0x2a0);
    *(f32 *)(sub + 0x694) = x;
    y = *(f32 *)(npc + 0x2a4);
    *(f32 *)(sub + 0x698) = y;
    z = *(f32 *)(npc + 0x2a8);
    *(f32 *)(sub + 0x69c) = z;
    *(f32 *)(sub + 0x6dc) = x - 200.0f;
    *(f32 *)(sub + 0x6e0) = 200.0f + x;
    *(f32 *)(sub + 0x6e4) = 100.0f + y;
    *(f32 *)(sub + 0x6e8) = y - 100.0f;
    *(f32 *)(sub + 0x6ec) = z - 100.0f;
    *(f32 *)(sub + 0x6f0) = 100.0f + z;
    *(void **)(npc + 0x6d4) = (void *)func_801e46a4;
    return 2;
}

} // extern "C"
