#include <common.h>

extern "C" {

extern f32 evtGetFloat(u8 *evt, s32 arg);
extern void *func_8009a45c(f32 x, f32 y, f32 z);
extern void func_8009a6e4(void *e, s32 a, u8 *pos);

s32 func_801e7e7c(u8 *evt, s32 isFirstCall);

s32 func_801e7e7c(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    f32 x = evtGetFloat(evt, args[0]);
    f32 y = evtGetFloat(evt, args[1]);
    f32 z = evtGetFloat(evt, args[2]);
    u8 *npc = *(u8 **)(evt + 0x168);
    void *e = func_8009a45c(x, y, z);
    (void)isFirstCall;
    *(void **)(npc + 0x52c) = e;
    func_8009a6e4(e, -1, npc + 0x24);
    return 2;
}

} // extern "C"
