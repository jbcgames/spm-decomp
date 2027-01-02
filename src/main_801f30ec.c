#include <common.h>

extern "C" {

extern f32 evtGetFloat(u8 *evt, s32 arg);
extern void shadowEntry(f32 x, f32 y, f32 z, f32 r);

s32 func_801f30ec(u8 *evt, s32 isFirstCall);

s32 func_801f30ec(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    f32 x = evtGetFloat(evt, args[0]);
    f32 y = evtGetFloat(evt, args[1]);
    f32 z = evtGetFloat(evt, args[2]);
    (void)isFirstCall;
    shadowEntry(x, y, z, 37.0f);
    return 0;
}

} // extern "C"
