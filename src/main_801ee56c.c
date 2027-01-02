#include <common.h>

extern "C" {

extern void *func_800b5bd0(s32 a, f32 x, f32 y, f32 z);
extern void func_800b5ca8(void *e, s32 a, u8 *pos);

s32 func_801ee56c(u8 *evt, s32 isFirstCall);

s32 func_801ee56c(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    void *e = func_800b5bd0(0, 0.0f, 0.0f, 0.0f);
    (void)isFirstCall;
    func_800b5ca8(e, -1, npc + 0x24);
    return 2;
}

} // extern "C"
