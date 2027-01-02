#include <common.h>

extern "C" {

extern u8 *npcGetPartById(u8 *npc, s32 id);
extern s32 animPoseGetGroupIdx(s32 poseId, const char *name);
extern s32 sprintf(char *buf, const char *fmt, ...);
extern void animPoseSetDispCallback(s32 poseId, void *cb, void *param);
extern void func_80231084(void);

s32 func_80230f7c(u8 *evt, s32 isFirstCall);

s32 func_80230f7c(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *part = npcGetPartById(npc, 2);
    s32 poseId;
    s32 i;
    char buf1[16];
    char buf2[16];

    (void)isFirstCall;
    npcGetPartById(npc, 6);
    poseId = *(s32 *)(npc + 0x44);

    *(s32 *)(part + 0x2a8) = animPoseGetGroupIdx(poseId, "aaaaaaaaaaaaaaaaaa\0bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb\0cccccccccccccccccccccccccccccccccccc\0grp_%d");
    *(s32 *)(part + 0x2b8) = animPoseGetGroupIdx(poseId, "aaaaaaaaaaaaaaaaaa\0bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb\0cccccccccccccccccccccccccccccccccccc\0grp_%d" + 0x13);
    *(s32 *)(part + 0x2c8) = animPoseGetGroupIdx(poseId, "aaaaaaaaaaaaaaaaaa\0bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb\0cccccccccccccccccccccccccccccccccccc\0grp_%d" + 0x38);

    for (i = 6; i < 18; i++)
    {
        part = npcGetPartById(npc, i);
        sprintf(buf1, "aaaaaaaaaaaaaaaaaa\0bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb\0cccccccccccccccccccccccccccccccccccc\0grp_%d" + 0x5d, 19 - (i - 6));
        sprintf(buf2, "aaaaaaaaaaaaaaaaaa\0bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb\0cccccccccccccccccccccccccccccccccccc\0grp_%d" + 0x5d, 18 - (i - 6));
        *(s32 *)(part + 0x2a8) = animPoseGetGroupIdx(poseId, buf1);
        *(s32 *)(part + 0x2b8) = animPoseGetGroupIdx(poseId, buf2);
    }

    animPoseSetDispCallback(poseId, (void *)func_80231084, npc);
    return 2;
}

} // extern "C"
