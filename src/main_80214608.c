#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern s32 evtGetValue(u8 *evt, s32 arg);
extern u8 *evtNpcNameToPtr(u8 *evt, const char *name);
extern u8 *animPoseGetAnimPosePtr(s32 id);
extern s32 animPoseGetGroupIdx(s32 id, const char *name);
extern void PSVECSubtract(const Vec *a, const Vec *b, Vec *ab);
extern f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern void evtSetFloat(u8 *evt, s32 var, f32 val);
extern const char *lbl_804a6f10[];

s32 func_80214608(u8 *evt);

s32 func_80214608(u8 *evt) {
    s32 *args = *(s32 **)(evt + 0x14);
    const char *name = (const char *)evtGetValue(evt, args[0]);
    s32 idx = evtGetValue(evt, args[1]);
    u8 *npc = evtNpcNameToPtr(evt, name);
    s32 poseId = *(s32 *)(npc + 0x44);
    u8 *pose = animPoseGetAnimPosePtr(poseId);
    Vec *verts = *(Vec **)(*(u8 **)(pose + 0x174));
    s32 g0 = animPoseGetGroupIdx(poseId, lbl_804a6f10[idx * 2]);
    s32 g1 = animPoseGetGroupIdx(poseId, lbl_804a6f10[idx * 2 + 1]);
    Vec diff;
    PSVECSubtract(&verts[g0], &verts[g1], &diff);
    f32 rx = angleABf(0.0f, 0.0f, diff.y, diff.z) - 90.0f;
    f32 ry = 0.0f;
    f32 rz = 180.0f + angleABf(0.0f, 0.0f, diff.x, diff.y);
    if ((u32)(idx - 1) <= 1U) {
        ry = 180.0f;
    }
    evtSetFloat(evt, args[2], verts[g1].x);
    evtSetFloat(evt, args[3], verts[g1].y);
    evtSetFloat(evt, args[4], verts[g1].z);
    evtSetFloat(evt, args[5], rx);
    evtSetFloat(evt, args[6], ry);
    evtSetFloat(evt, args[7], rz);
    return 2;
}

} // extern "C"
