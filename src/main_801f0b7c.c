#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern u8 *animPoseGetAnimPosePtr(s32 id);
extern s32 animPoseGetGroupIdxSubname(s32 id, const char *name);
extern Vec lbl_8033e1c8;

void func_801f0b7c(u8 *part, const char *subname);

void func_801f0b7c(u8 *part, const char *subname) {
    u8 *npc = *(u8 **)(part + 0x388);
    s32 poseId = *(s32 *)(npc + 0x44);
    u8 *pose = animPoseGetAnimPosePtr(poseId);
    if (pose != 0 && *(s32 *)(pose + 0x178) > 0 && *(u8 **)(pose + 0x174) != 0) {
        Vec *arr = **(Vec ***)(pose + 0x174);
        s32 idx = animPoseGetGroupIdxSubname(poseId, subname);
        if (idx >= 0) {
            Vec v = arr[idx];
            Vec z1 = { 0.0f, 0.0f, 0.0f };
            Vec z2 = { 0.0f, 0.0f, 0.0f };
            *(Vec *)(part + 8) = v;
            *(Vec *)(part + 0x20) = z1;
            *(Vec *)(part + 0xe8) = z2;
            if (v.x == v.x && v.y == v.y && v.z == v.z) {
                return;
            }
        }
    }
    u8 *n2 = *(u8 **)(part + 0x388);
    *(f32 *)(part + 8) = *(f32 *)(n2 + 0x2a0);
    *(f32 *)(part + 0xc) = *(f32 *)(n2 + 0x2a4);
    *(f32 *)(part + 0x10) = *(f32 *)(n2 + 0x2a8);
    Vec def = lbl_8033e1c8;
    *(Vec *)(part + 0x20) = def;
    *(f32 *)(part + 0xec) = *(f32 *)(npc + 0xdc);
}

} // extern "C"
