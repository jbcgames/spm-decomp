#include <common.h>

extern "C" {

extern f32 evtGetFloat(u8 *evt, s32 var);
extern f32 reviseAngle(f32 a);

s32 func_802174f4(u8 *evt, s32 isFirstCall);

s32 func_802174f4(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    f32 v = evtGetFloat(evt, args[0]);
    (void)isFirstCall;
    if (*(s32 *)(npc + 0x2ec) == 0) {
        *(f32 *)(npc + 0xbc) = reviseAngle(v);
    } else {
        *(f32 *)(npc + 0xb4) = reviseAngle(v);
    }
    return 2;
}

} // extern "C"
