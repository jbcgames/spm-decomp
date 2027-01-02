#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 var);
extern u8 *evtNpcNameToPtr(u8 *evt, const char *name);
extern void animPoseWorldPositionEvalOn(s32 pose);

s32 func_802145bc(u8 *evt, s32 isFirstCall);

s32 func_802145bc(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    (void)isFirstCall;
    animPoseWorldPositionEvalOn(*(s32 *)(evtNpcNameToPtr(evt, (const char *)evtGetValue(evt, args[0])) + 0x44));
    return 2;
}

} // extern "C"
