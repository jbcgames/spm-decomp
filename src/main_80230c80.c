#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 expr);
extern u32 *animPoseGetAnimPosePtr(s32 poseId);

s32 func_80230c80(u8 *evt, s32 isFirstCall);

s32 func_80230c80(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    s32 flag = evtGetValue(evt, args[0]);
    u32 mask = (u32)args[1];
    u8 *npc = *(u8 **)(evt + 0x168);
    u32 *pose = animPoseGetAnimPosePtr(*(s32 *)(npc + 0x44));

    (void)isFirstCall;
    if (flag != 0)
    {
        *pose |= mask;
    }
    else
    {
        *pose &= ~mask;
    }
    return 2;
}

} // extern "C"
