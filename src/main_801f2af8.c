#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern u8 *marioGetPtr(void);
extern u8 *animPoseGetAnimPosePtr(s32 id);
extern s32 animPoseGetGroupIdxSubname(s32 id, const char *name);
extern f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern f32 reviseAngle(f32 angle);
extern char lbl_8033e674[];

s32 func_801f2af8(u8 *evt);

s32 func_801f2af8(u8 *evt) {
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *mario = marioGetPtr();
    s32 poseId = *(s32 *)(npc + 0x44);
    u8 *pose = animPoseGetAnimPosePtr(poseId);
    if (pose == 0 || *(s32 *)(pose + 0x178) <= 0) {
        return 0;
    }
    u8 *p = *(u8 **)(pose + 0x174);
    if (p == 0) {
        return 0;
    }
    Vec *arr = *(Vec **)p;
    s32 idx = animPoseGetGroupIdxSubname(poseId, lbl_8033e674 + 9);
    if (idx < 0) {
        return 0;
    }
    Vec v = arr[idx];
    *(f32 *)(mario + 0x5c) = v.x;
    *(f32 *)(mario + 0x60) = v.y;
    *(f32 *)(mario + 0x64) = v.z;
    f32 ang = reviseAngle(90.0f - angleABf(*(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a8), v.x, v.z));
    *(f32 *)(mario + 0x184) = 0.0f;
    *(f32 *)(mario + 0x180) = 0.0f;
    *(f32 *)(mario + 0xb4) = ang;
    if (*(s32 *)(npc + 0x518) <= 1) {
        *(f32 *)(mario + 0xb8) = 0.0f;
    } else {
        *(f32 *)(mario + 0xb8) = -90.0f;
    }
    return 0;
}

} // extern "C"
