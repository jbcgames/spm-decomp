#include <common.h>

extern "C" {

extern u8 *npcIdToPtr(s32 id);
extern s32 animPoseGetGroupIdx(s32 poseId, const char *name);
extern char lbl_8033f1d8[];

s32 func_801f7b38(u8 *npc, s32 groupIdx);

s32 func_801f7b38(u8 *npc, s32 groupIdx) {
    u8 *work = *(u8 **)(npc + 0x510);
    u8 *other = npcIdToPtr(*(s32 *)(npc + 0x518));
    s32 otherVal = (other != 0) ? *(s32 *)(*(u8 **)(other + 0x510) + 4) : 0;
    if (otherVal <= *(s32 *)(work + 0)) {
        return 0;
    }
    if (*(s32 *)(npc + 0x51c) != 0) {
        return 0;
    }
    f32 diff = 1000.0f * (*(f32 *)(npc + 0x45c) - *(f32 *)(npc + 0x44c));
    if (diff <= 0.0f) {
        if (groupIdx == animPoseGetGroupIdx(*(s32 *)(npc + 0x44), lbl_8033f1d8)) {
            return 1;
        }
        if (groupIdx == animPoseGetGroupIdx(*(s32 *)(npc + 0x44), lbl_8033f1d8 + 6)) {
            return 1;
        }
        if (groupIdx == animPoseGetGroupIdx(*(s32 *)(npc + 0x44), lbl_8033f1d8 + 0xc)) {
            return 1;
        }
    } else if (diff <= 1000.0f) {
        if (groupIdx == animPoseGetGroupIdx(*(s32 *)(npc + 0x44), lbl_8033f1d8)) {
            return 1;
        }
        if (groupIdx == animPoseGetGroupIdx(*(s32 *)(npc + 0x44), lbl_8033f1d8 + 6)) {
            return 1;
        }
    } else if (diff <= 2000.0f) {
        if (groupIdx == animPoseGetGroupIdx(*(s32 *)(npc + 0x44), lbl_8033f1d8)) {
            return 1;
        }
    }
    return 0;
}

} // extern "C"
