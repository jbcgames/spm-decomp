#include <common.h>

extern "C" {

extern const char lbl_80342e40[];
extern void func_802246ec(void);
extern u8 *evtNpcNameToPtr(u8 *evt, const char *name);
extern void animPoseSetDispCallback(s32 pose, void *cb, void *param);

s32 func_8022476c(u8 *evt, s32 isFirstCall);

s32 func_8022476c(u8 *evt, s32 isFirstCall)
{
    u8 *p = evtNpcNameToPtr(evt, lbl_80342e40);
    (void)isFirstCall;
    animPoseSetDispCallback(*(s32 *)(p + 0x44), (void *)func_802246ec, p);
    return 2;
}

} // extern "C"
