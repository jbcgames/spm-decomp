#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 arg);
extern f32 evtGetFloat(u8 *evt, s32 arg);
extern void *func_8009ad28(s32 a, f32 x, f32 y, f32 z);
extern void effSetName(void *e, s32 name);

s32 func_801f4784(u8 *evt, s32 isFirstCall);

s32 func_801f4784(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    s32 name = evtGetValue(evt, args[0]);
    f32 x = evtGetFloat(evt, args[1]);
    f32 y = evtGetFloat(evt, args[2]);
    f32 z = evtGetFloat(evt, args[3]);
    (void)isFirstCall;
    effSetName(func_8009ad28(0, x, y, z), name);
    return 2;
}

} // extern "C"
