#include <common.h>

extern "C" {

extern void animPoseRelease(s32 pose);
extern void __memFree(s32 heap, void *p);

void func_8024c50c(u8 *arg);

void func_8024c50c(u8 *arg)
{
    u8 *wp = *(u8 **)(arg + 0xc);
    if (*(s32 *)(wp + 0x18) >= 0) {
        animPoseRelease(*(s32 *)(wp + 0x18));
        *(s32 *)(wp + 0x18) = -1;
    }
    __memFree(1, wp);
}

} // extern "C"
