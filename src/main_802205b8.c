#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 var);
extern u8 *evtNpcNameToPtr(u8 *evt, const char *name);
extern void evtSetFloat(u8 *evt, s32 var, f32 val);

s32 func_802205b8(u8 *evt, s32 isFirstCall);

s32 func_802205b8(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = evtNpcNameToPtr(evt, (const char *)evtGetValue(evt, args[0]));
    (void)isFirstCall;
    evtSetFloat(evt, args[1], *(f32 *)(npc + 0x4bc));
    return 2;
}

} // extern "C"
