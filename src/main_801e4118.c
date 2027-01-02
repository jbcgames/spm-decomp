#include <common.h>

extern "C" {

extern u8 *func_801c2480(u8 *npc, s32 a);
extern void func_801c9ae4(u8 *npc, s32 a, f32 f);

s32 func_801e4118(u8 *evt, s32 isFirstCall);

s32 func_801e4118(u8 *evt, s32 isFirstCall)
{
    u8 *p = func_801c2480(*(u8 **)(evt + 0x168), 0);
    (void)isFirstCall;
    func_801c9ae4(*(u8 **)(evt + 0x168), *(s32 *)(p + 0x378), 60.0f);
    return 2;
}

} // extern "C"
