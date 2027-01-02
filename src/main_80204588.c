#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 var);
extern f32 intplGetValue(s32 mode, s32 t, s32 max, f32 start, f32 end);

s32 func_80204588(u8 *evt, s32 isFirstCall);

s32 func_80204588(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 t = evtGetValue(evt, args[0]);
    (void)isFirstCall;
    *(f32 *)(npc + 0xb8) = intplGetValue(5, t, 1000, 1080.0f, 0.0f);
    return 2;
}

} // extern "C"
