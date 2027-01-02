#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 var);
extern u8 *evtNpcNameToPtr(u8 *evt, const char *name);
extern void func_80043ca4(s32 pose);

s32 func_8021fb40(u8 *evt, s32 isFirstCall);

s32 func_8021fb40(u8 *evt, s32 isFirstCall)
{
    s32 pose = *(s32 *)(evtNpcNameToPtr(evt, (const char *)evtGetValue(evt, (*(s32 **)(evt + 0x14))[0])) + 0x44);
    (void)isFirstCall;
    if (pose != -1) {
        func_80043ca4(pose);
    }
    return 2;
}

} // extern "C"
