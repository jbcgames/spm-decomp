#include <common.h>

extern "C" {

extern const char *lbl_804ac588[];
extern s32 animPoseGetGroupIdx(s32 poseId, const char *name);

s32 func_80215234(u8 *part, s32 target);

s32 func_80215234(u8 *part, s32 target)
{
    u32 i;

    for (i = 0; i < 7U; i++)
    {
        if (target == animPoseGetGroupIdx(*(s32 *)(part + 0x44), lbl_804ac588[i]))
        {
            return 1;
        }
    }
    return 0;
}

} // extern "C"
