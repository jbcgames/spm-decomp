#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 arg);
extern s32 func_8025152c(s32 a, f32 x, f32 y, f32 z, f32 s);
extern void evtSetValue(u8 *evt, s32 var, s32 val);
extern void effSoftDelete(s32 e);

s32 func_801f3028(u8 *evt, s32 isFirstCall);

s32 func_801f3028(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 var = args[0];
    s32 cur = evtGetValue(evt, var);
    s32 flag = evtGetValue(evt, args[1]);
    f32 scale = *(f32 *)(npc + 0xe4);
    (void)isFirstCall;
    if (flag != 0) {
        s32 e = func_8025152c(0, *(f32 *)(npc + 0x2a0), 35.0f * scale + *(f32 *)(npc + 0x2a4), *(f32 *)(npc + 0x2a8) - 5.0f, scale);
        evtSetValue(evt, var, e);
    } else {
        effSoftDelete(cur);
        evtSetValue(evt, var, 0);
    }
    return 2;
}

} // extern "C"
