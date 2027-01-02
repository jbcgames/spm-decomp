#include <common.h>

extern "C" {

extern void *func_80252da0(s32 a, f32 x, f32 y, f32 z);
extern void func_80252e78(void *e, s32 a, u8 *pos);

s32 func_8020fea4(u8 *evt, s32 isFirstCall);

s32 func_8020fea4(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    void *e;
    (void)isFirstCall;
    e = func_80252da0(0, *(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a4), *(f32 *)(npc + 0x2a8));
    *(void **)(npc + 0x510) = e;
    func_80252e78(e, -1, npc + 0x24);
    return 2;
}

} // extern "C"
