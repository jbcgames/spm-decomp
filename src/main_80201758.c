#include <common.h>

extern "C" {

extern f32 evtGetFloat(u8 *evt, s32 var);
extern void func_801c9ae4(u8 *npc, s32 a, f32 f);

s32 func_80201758(u8 *evt, s32 isFirstCall);

s32 func_80201758(u8 *evt, s32 isFirstCall)
{
    f32 f = evtGetFloat(evt, (*(s32 **)(evt + 0x14))[0]);
    (void)isFirstCall;
    func_801c9ae4(*(u8 **)(evt + 0x168), 2, f);
    return 2;
}

} // extern "C"
