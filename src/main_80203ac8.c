#include <common.h>

extern "C" {

extern const char lbl_803402ac[];
extern void func_80203a48(void);
extern u8 *evtNpcNameToPtr(u8 *evt, const char *name);
extern void animPoseSetDispCallback(s32 pose, void *cb, void *param);

s32 func_80203ac8(u8 *evt, s32 isFirstCall);

s32 func_80203ac8(u8 *evt, s32 isFirstCall)
{
    u8 *p = evtNpcNameToPtr(evt, lbl_803402ac);
    (void)isFirstCall;
    animPoseSetDispCallback(*(s32 *)(p + 0x44), (void *)func_80203a48, p);
    return 2;
}

} // extern "C"
