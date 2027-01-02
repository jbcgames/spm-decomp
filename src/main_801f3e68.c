#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 arg);
extern f32 evtGetFloat(u8 *evt, s32 arg);
extern void *func_8009cfe0(s32 a, f32 x, f32 y, f32 z);
extern void func_8009d134(void *e, s32 a, u8 *pos);

s32 func_801f3e68(u8 *evt, s32 isFirstCall);

s32 func_801f3e68(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    s32 type = evtGetValue(evt, args[0]);
    f32 x = evtGetFloat(evt, args[1]);
    f32 y = evtGetFloat(evt, args[2]);
    f32 z = evtGetFloat(evt, args[3]);
    u8 *npc = *(u8 **)(evt + 0x168);
    void *e = func_8009cfe0(type, x, y, z);
    (void)isFirstCall;
    func_8009d134(e, -1, npc + 0x24);
    return 2;
}

} // extern "C"
