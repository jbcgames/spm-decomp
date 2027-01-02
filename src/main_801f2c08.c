#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern u8 *marioGetPtr(void);
extern u8 *npcIdToPtr(s32 id);
extern u8 *animPoseGetAnimPosePtr(s32 id);
extern s32 animPoseGetGroupIdxSubname(s32 id, const char *name);
extern char lbl_8033e674[];

s32 func_801f2c08(u8 *evt);

s32 func_801f2c08(u8 *evt) {
    u8 *npc = *(u8 **)(evt + 0x168);
    marioGetPtr();
    u8 *other = npcIdToPtr(*(s32 *)(npc + 0x510));
    if (other == 0) {
        return 2;
    }
    s32 poseId = *(s32 *)(other + 0x44);
    u8 *pose = animPoseGetAnimPosePtr(poseId);
    if (pose == 0 || *(s32 *)(pose + 0x178) <= 0) {
        return 2;
    }
    u8 *p = *(u8 **)(pose + 0x174);
    if (p == 0) {
        return 2;
    }
    Vec *arr = *(Vec **)p;
    s32 idx = animPoseGetGroupIdxSubname(poseId, lbl_8033e674 + 9);
    if (idx < 0) {
        return 2;
    }
    Vec v = arr[idx];
    *(f32 *)(npc + 0x2a0) = v.x;
    *(f32 *)(npc + 0x2a4) = v.y;
    *(f32 *)(npc + 0x2a8) = v.z;
    idx = animPoseGetGroupIdxSubname(poseId, lbl_8033e674 + 0x14);
    if (idx < 0) {
        return 2;
    }
    v = arr[idx];
    *(f32 *)(npc + 0x2a0) = (*(f32 *)(npc + 0x2a0) + v.x) * 0.5f;
    *(f32 *)(npc + 0x2a4) = (*(f32 *)(npc + 0x2a4) + v.y) * 0.5f;
    *(f32 *)(npc + 0x2a8) = (*(f32 *)(npc + 0x2a8) + v.z) * 0.5f;
    return 2;
}

} // extern "C"
