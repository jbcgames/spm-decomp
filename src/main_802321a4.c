#include <common.h>

extern "C" {

extern s32 irand(s32 max);
extern void *func_800a1260(s32 a, s32 b, s32 c, s32 d, f32 x, f32 y, f32 z, f32 s);
extern void func_800a13f0(void *e, s32 a, u8 *pos);

s32 func_802321a4(u8 *evt, s32 isFirstCall);

s32 func_802321a4(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    void *e;
    (void)isFirstCall;
    e = func_800a1260(4, 0, irand(90) + 30, 0, 0.0f, 0.0f, 0.0f, 1.0f);
    *(void **)(npc + 0x518) = e;
    func_800a13f0(e, *(s32 *)(evt + 0x158), npc + 0x24);
    e = func_800a1260(4, 0, irand(90) + 30, 0, 0.0f, 0.0f, 0.0f, 1.0f);
    *(void **)(npc + 0x51c) = e;
    func_800a13f0(e, *(s32 *)(evt + 0x158), npc + 0x24);
    return 2;
}

} // extern "C"
