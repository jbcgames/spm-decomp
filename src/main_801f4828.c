#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 arg);
extern f32 evtGetFloat(u8 *evt, s32 arg);
extern void *func_80094e44(s32 type, f32 x, f32 y, f32 z);
extern void func_800953e0(void *e, s32 a, s32 b, s32 c, s32 d);
extern void effSetName(void *e, s32 name);

s32 func_801f4828(u8 *evt, s32 isFirstCall);

s32 func_801f4828(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    s32 name = evtGetValue(evt, args[0]);
    s32 type = evtGetValue(evt, args[1]);
    f32 x = evtGetFloat(NULL, -50000000);
    f32 y = evtGetFloat(NULL, -49999999);
    void *e = func_80094e44(type, x, y, 100.0f);
    (void)isFirstCall;
    func_800953e0(e, 0, 0, 1, 0);
    effSetName(e, name);
    return 2;
}

} // extern "C"
