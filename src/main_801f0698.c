#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 arg);
extern u8 *func_80130e80(s32 a);
extern void animPoseMain(s32 id);
extern f32 animPoseGetLoopTimes(s32 id);

s32 func_801f0698(u8 *evt, s32 isFirstCall);

s32 func_801f0698(u8 *evt, s32 isFirstCall)
{
    u8 *p;
    evtGetValue(evt, (*(s32 **)(evt + 0x14))[0]);
    p = func_80130e80(0);
    if (p == NULL) {
        return 2;
    }
    if (isFirstCall != 0) {
        *(u16 *)(p + 0) &= ~0x200U;
    }
    animPoseMain(*(s32 *)(p + 0xc));
    if (animPoseGetLoopTimes(*(s32 *)(p + 0xc)) < 1.0f) {
        return 0;
    }
    return 2;
}

} // extern "C"
