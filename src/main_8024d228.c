#include <common.h>

extern "C" {

extern void animPoseRelease(s32 pose);
extern void __memFree(s32 heap, void *p);

void func_8024d228(u8 *arg);

void func_8024d228(u8 *arg)
{
    u8 *wp = *(u8 **)(arg + 0xc);
    if (*(s32 *)(wp + 0x1c) >= 0) {
        animPoseRelease(*(s32 *)(wp + 0x1c));
        *(s32 *)(wp + 0x1c) = -1;
    }
    __memFree(1, wp);
}

} // extern "C"
