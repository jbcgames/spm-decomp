#include <common.h>

extern "C" {

extern void *func_800a1260(s32 a, s32 b, s32 c, s32 d, f32 x, f32 y, f32 z, f32 s);
extern void func_800a13f0(void *e, s32 a, u8 *pos);

s32 func_80231874(u8 *evt, s32 isFirstCall);

s32 func_80231874(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    void *e = func_800a1260(3, 1, 0, 0, 0.0f, 0.0f, 0.0f, 1.0f);
    (void)isFirstCall;
    func_800a13f0(e, -1, npc + 0x24);
    return 2;
}

} // extern "C"
