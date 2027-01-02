#include <common.h>
#include <wii/gx.h>

typedef struct {
    u8 pad_00[0x54];
    s32 poseId; // 0x54
    u8 pad_58[0xB4];
    u8 r; // 0x10C
    u8 g; // 0x10D
    u8 b; // 0x10E
    u8 a; // 0x10F
} NpcPart801D6F30;

extern "C" {
NpcPart801D6F30 * npcGetPartById(void * npc, s32 id);
f32 animPoseGetLoopTimes(s32 poseId);
s32 animPoseGetGroupIdx(s32 poseId, const char * name);
f32 intplGetValue(s32 mode, f32 start, f32 end, s32 time, s32 duration);
void animPoseSetMaterialEvtColor(s32 poseId, GXColor color);
void animPoseSetFlagF0On(s32 poseId, u32 flag);
s32 func_801d6f30(void * npc, s32 groupIdx);
}

s32 func_801d6f30(void * npc, s32 groupIdx) {
    NpcPart801D6F30 * part = npcGetPartById(npc, 2);
    s32 frame = (s32)(150.0f * animPoseGetLoopTimes(part->poseId)) % 150;
    s32 alpha;

    if (groupIdx == animPoseGetGroupIdx(part->poseId, "baria1")) {
        if (frame <= 15) {
            alpha = (s32)intplGetValue(0, 0.0f, 255.0f, frame, 15);
        } else if (frame <= 19) {
            alpha = 255;
        } else if (frame <= 100) {
            alpha = (s32)intplGetValue(0, 255.0f, 0.0f, frame - 20, 80);
        } else {
            alpha = 0;
        }
    } else if (groupIdx == animPoseGetGroupIdx(part->poseId, "baria2")) {
        if (frame <= 29) {
            alpha = 0;
        } else if (frame <= 45) {
            alpha = (s32)intplGetValue(0, 0.0f, 255.0f, frame - 30, 15);
        } else if (frame <= 49) {
            alpha = 255;
        } else if (frame <= 130) {
            alpha = (s32)intplGetValue(0, 255.0f, 0.0f, frame - 50, 80);
        } else {
            alpha = 0;
        }
    } else if (groupIdx == animPoseGetGroupIdx(part->poseId, "baria3")) {
        if (frame <= 10) {
            alpha = (s32)intplGetValue(0, 30.0f, 0.0f, frame, 10);
        } else if (frame <= 59) {
            alpha = 0;
        } else if (frame <= 75) {
            alpha = (s32)intplGetValue(0, 0.0f, 255.0f, frame - 60, 15);
        } else if (frame <= 79) {
            alpha = 255;
        } else if (frame <= 150) {
            alpha = (s32)intplGetValue(0, 255.0f, 30.0f, frame - 80, 70);
        } else {
            alpha = 30;
        }
    } else if (groupIdx == animPoseGetGroupIdx(part->poseId, "baria4")) {
        if (frame <= 40) {
            alpha = (s32)intplGetValue(0, 127.0f, 0.0f, frame, 40);
        } else if (frame <= 89) {
            alpha = 0;
        } else if (frame <= 105) {
            alpha = (s32)intplGetValue(0, 0.0f, 255.0f, frame - 90, 15);
        } else if (frame <= 109) {
            alpha = 255;
        } else if (frame <= 150) {
            alpha = (s32)intplGetValue(0, 255.0f, 127.0f, frame - 110, 40);
        } else {
            alpha = 127;
        }
    } else if (groupIdx == animPoseGetGroupIdx(part->poseId, "baria5")) {
        if (frame <= 70) {
            alpha = (s32)intplGetValue(0, 221.0f, 0.0f, frame, 70);
        } else if (frame <= 119) {
            alpha = 0;
        } else if (frame <= 135) {
            alpha = (s32)intplGetValue(0, 0.0f, 255.0f, frame - 120, 15);
        } else if (frame <= 139) {
            alpha = 255;
        } else if (frame <= 150) {
            alpha = (s32)intplGetValue(0, 255.0f, 221.0f, frame - 140, 10);
        } else {
            alpha = 221;
        }
    } else {
        alpha = 255;
    }

    GXColor col = { part->r, part->g, part->b, (u8)alpha };
    animPoseSetMaterialEvtColor(part->poseId, col);
    animPoseSetFlagF0On(part->poseId, 0x2000);
    return 0;
}
