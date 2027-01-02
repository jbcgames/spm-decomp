#include <common.h>

extern "C" {

extern void func_801d9d6c(void);
extern void animPoseSetDispCallBack2(s32 pose, void *cb, void *param);

s32 func_801d9f00(u8 *evt, s32 isFirstCall);

s32 func_801d9f00(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    (void)isFirstCall;
    animPoseSetDispCallBack2(*(s32 *)(npc + 0x44), (void *)func_801d9d6c, npc);
    return 2;
}

} // extern "C"
