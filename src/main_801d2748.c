#include <common.h>

extern "C" {

extern s32 irand(s32 max);
extern void func_801e46a4(void);

s32 func_801d2748(u8 *evt, s32 isFirstCall);

s32 func_801d2748(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    (void)isFirstCall;
    *(f32 *)(npc + 0x528) = (f32)irand(359);
    *(f32 *)(npc + 0x52c) = (f32)irand(359);
    *(f32 *)(npc + 0x534) = 1.0f;
    *(void **)(npc + 0x6d4) = (void *)func_801e46a4;
    return 2;
}

} // extern "C"
