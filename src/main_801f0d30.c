#include <common.h>

extern "C" {

extern void animPoseWorldPositionEvalOn(s32 pose);

s32 func_801f0d30(u8 *evt, s32 isFirstCall);

s32 func_801f0d30(u8 *evt, s32 isFirstCall)
{
    (void)isFirstCall;
    animPoseWorldPositionEvalOn(*(s32 *)(*(u8 **)(evt + 0x168) + 0x44));
    return 2;
}

} // extern "C"
