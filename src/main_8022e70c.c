#include <common.h>

extern "C" {

extern s32 animPoseGetGroupIdx(s32 poseId, const char *name);
extern u8 *npcGetPartById(u8 *npc, s32 id);
extern s32 animPoseGetShapeIdx(s32 poseId, const char *name);
extern void animPoseDrawShape(s32 poseId, s32 shapeIdx);

s32 func_8022e70c(u8 *npc, s32 groupIdx);

s32 func_8022e70c(u8 *npc, s32 groupIdx)
{
    if (groupIdx == animPoseGetGroupIdx(*(s32 *)(npc + 0x44), "aaaaaaaa\0bbbbbbbbb\0cccccccccc"))
    {
        u8 *part = npcGetPartById(npc, 6);
        if ((*(u32 *)(part + 0x2c) & 1U) == 0)
        {
            s32 shape = animPoseGetShapeIdx(*(s32 *)(part + 0x54), "aaaaaaaa\0bbbbbbbbb\0cccccccccc" + 9);
            animPoseDrawShape(*(s32 *)(part + 0x54), shape);
        }

        part = npcGetPartById(npc, 5);
        if ((*(u32 *)(part + 0x2c) & 1U) == 0)
        {
            s32 shape = animPoseGetShapeIdx(*(s32 *)(part + 0x54), "aaaaaaaa\0bbbbbbbbb\0cccccccccc" + 0x13);
            animPoseDrawShape(*(s32 *)(part + 0x54), shape);
        }

        return 1;
    }
    return 0;
}

} // extern "C"
