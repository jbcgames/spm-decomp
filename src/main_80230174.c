#include <common.h>

extern "C" {

extern void *func_800b3884(s32 a, f32 x, f32 y, f32 z);
extern void func_800b3a60(void *e, s32 a, u8 *pos);

s32 func_80230174(u8 *evt, s32 isFirstCall);

s32 func_80230174(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    void *e;
    (void)isFirstCall;
    e = func_800b3884(0, *(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a4), *(f32 *)(npc + 0x2a8));
    func_800b3a60(e, -1, npc + 0x24);
    *(void **)(npc + 0x514) = e;
    return 2;
}

} // extern "C"
