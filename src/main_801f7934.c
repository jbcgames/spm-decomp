#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 arg);
extern f32 func_801c38b4(u8 *npc);
extern void func_800c7944(s32 a, f32 x, f32 y, f32 z);
extern void func_801e3a1c(u8 *npc, s32 a, s32 b);

s32 func_801f7934(u8 *evt, s32 isFirstCall);

s32 func_801f7934(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 a = evtGetValue(evt, args[0]);
    s32 b = evtGetValue(evt, args[1]);
    f32 h = func_801c38b4(npc);
    (void)isFirstCall;
    func_800c7944(0, *(f32 *)(npc + 0x2a0), 0.5f * h + *(f32 *)(npc + 0x2a4), *(f32 *)(npc + 0x2a8) - 2.0f);
    func_801e3a1c(npc, a, b);
    return 2;
}

} // extern "C"
